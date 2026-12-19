from opendbc.can.parser import CANParser
from opendbc.car import structs
from opendbc.car.car_helpers import interfaces
from opendbc.car.toyota.values import CAR
from openpilot.cereal import messaging
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.car import toyota_lkas_hud as hud

DBC = "toyota_secoc_pt_generated"

# Camera LKAS_HUD as logged on the RAV4 Prime (parked): sensitivity high, steering vibration, centre tracing on
STOCK = bytes.fromhex("28840a0f10310011")


def rav4_prime_ci():
  CarInterface = interfaces[CAR.TOYOTA_RAV4_PRIME]
  CP = CarInterface.get_non_essential_params(CAR.TOYOTA_RAV4_PRIME)
  CP_SP = CarInterface.get_non_essential_params_sp(CP, CAR.TOYOTA_RAV4_PRIME)
  CI = CarInterface(CP, CP_SP)
  CI.CS.secoc_key = CI.CC.secoc_key = bytes(16)
  CI.update([(0, [])])
  return CI


def sent_lkas_hud(CI, settings=None) -> bytes:
  CC = messaging.new_message('carControl').as_reader().carControl
  CC_SP = messaging.new_message('carControlSP').as_reader().carControlSP
  _, can_sends = CI.apply(CC, CC_SP, 0)  # frame 0 sends the HUD
  if settings is not None:
    can_sends = settings.apply(can_sends)
  frames = [dat for addr, dat, bus in can_sends if addr == hud.LKAS_HUD and bus == hud.CAR_BUS]
  assert len(frames) == 1
  return frames[0]


def decode(dat: bytes) -> dict:
  cp = CANParser(DBC, [("LKAS_HUD", 0)], 0)
  cp.update([(0, [(hud.LKAS_HUD, dat, 0)])])
  return dict(cp.vl["LKAS_HUD"])


class TestActive(OpenpilotTestCase):
  def test_only_rav4_prime(self):
    CP = structs.CarParams(brand="toyota", carFingerprint=CAR.TOYOTA_RAV4_PRIME)
    assert hud.active(CP)
    for car in (CAR.TOYOTA_SIENNA_4TH_GEN, CAR.TOYOTA_RAV4_TSS2, CAR.TOYOTA_YARIS):
      assert not hud.active(structs.CarParams(brand="toyota", carFingerprint=car))

  def test_not_when_passive(self):
    assert not hud.active(structs.CarParams(brand="toyota", carFingerprint=CAR.TOYOTA_RAV4_PRIME, passive=True))


class TestMerge(OpenpilotTestCase):
  def test_settings_follow_camera_rest_follows_openpilot(self):
    sent = bytes.fromhex("54040c00003c0802")  # logged from openpilot
    out = hud.merge(sent, STOCK)
    for i in range(8):
      mask = hud.FOLLOW_BITS.get(i, 0)
      assert out[i] & mask == STOCK[i] & mask
      assert out[i] & ~mask & 0xFF == sent[i] & ~mask & 0xFF
    # openpilot keeps the lines, LKAS status and LDA_MALFUNCTION; everything the dashboard needs matches the camera
    assert out == bytes.fromhex("54040a0f10390811")

  def test_follow_bits(self):
    assert hud.FOLLOW_BITS == {2: 0x06, 3: 0x0F, 4: 0x10, 5: 0x05, 7: 0x13}

  def test_dbc_signals(self):
    """The masks line up with what the DBC knows: sensitivity and SET_ME_X01."""
    out = decode(hud.merge(bytes(8), STOCK))
    assert out["LDA_SENSITIVITY"] == 1
    assert out["SET_ME_X01"] == 0  # steering vibration
    assert out["SET_ME_X02"] == 0x11
    assert out["LKAS_STATUS"] == 0 and out["LDA_MALFUNCTION"] == 0  # not copied
    assert decode(hud.merge(bytes(8), bytes.fromhex("0004040000340001")))["SET_ME_X01"] == 1  # buzzer


class TestCarController(OpenpilotTestCase):
  """Run the real Toyota car controller with what card.py does around it."""

  def test_stock_controller_sends_fixed_settings(self):
    out = decode(sent_lkas_hud(rav4_prime_ci()))
    assert out["LDA_SENSITIVITY"] == 2 and out["SET_ME_X01"] == 1 and out["SET_ME_X02"] == 2

  def test_settings_follow_camera(self):
    CI = rav4_prime_ci()
    settings = hud.LkasHudSettings()
    assert sent_lkas_hud(CI, settings) == sent_lkas_hud(rav4_prime_ci())  # nothing seen from the camera yet
    settings.update([(0, [(hud.LKAS_HUD, STOCK, hud.CAMERA_BUS), (hud.LKAS_HUD, bytes(8), 0)])])
    dat = sent_lkas_hud(rav4_prime_ci(), settings)
    out = decode(dat)
    assert out["LDA_SENSITIVITY"] == 1 and out["SET_ME_X01"] == 0 and out["SET_ME_X02"] == 0x11
    assert dat[3] == 0x0F and dat[4] & 0x10 and dat[5] & 0x01
    assert out["LDA_MALFUNCTION"] == 0  # openpilot's, not the camera's

  def test_ignores_other_buses_and_messages(self):
    settings = hud.LkasHudSettings()
    settings.update([(0, [(hud.LKAS_HUD, STOCK, 0), (0x2E4, STOCK, hud.CAMERA_BUS)])])
    assert settings.stock is None
    msgs = [(0x2E4, bytes(8), 0), (hud.LKAS_HUD, bytes(8), 1)]
    settings.stock = STOCK
    assert settings.apply(msgs) == msgs
