"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import time
from collections import defaultdict
from types import SimpleNamespace

from opendbc.car import structs
from opendbc.car.car_helpers import interfaces
from opendbc.car.toyota.values import CAR, ToyotaFlags
from openpilot.cereal import log, messaging
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.car import toyota_follow_distance as tfd
from openpilot.sunnypilot.sunnylink import virtual_params
from openpilot.sunnypilot.sunnylink.utils import save_param_from_base64_encoded_string


def state_dir(monkeypatch):
  import tempfile
  with tempfile.TemporaryDirectory() as d:
    monkeypatch.setattr(tfd, "STATE_DIR", d)
    yield d


def secoc_cp(**kwargs) -> structs.CarParams:
  cp = structs.CarParams(brand="toyota", carFingerprint=CAR.TOYOTA_RAV4_PRIME, openpilotLongitudinalControl=True)
  cp.flags = int(CAR.TOYOTA_RAV4_PRIME.config.flags)
  for k, v in kwargs.items():
    setattr(cp, k, v)
  return cp


def wait_param(params, key, expected, timeout=2.0):
  """card writes the personality without blocking, so give the write a moment to land."""
  deadline = time.monotonic() + timeout
  while params.get(key) != expected and time.monotonic() < deadline:
    time.sleep(0.01)
  return params.get(key)


class FakeCI:
  def __init__(self):
    self.CS = SimpleNamespace(pcm_follow_distance=0)
    self.parser = SimpleNamespace(vl_all={"PCM_CRUISE_2": defaultdict(list)})
    self.can_parsers = defaultdict(lambda: self.parser)

  def receive(self, gap: int | None):
    """A CAN batch: gap None means PCM_CRUISE_2 wasn't in it."""
    self.parser.vl_all["PCM_CRUISE_2"]["PCM_FOLLOW_DISTANCE"] = [] if gap is None else [gap]
    if gap is not None:
      self.CS.pcm_follow_distance = gap


class TestSupport(OpenpilotTestCase):
  def test_secoc_platforms_only(self):
    assert CAR.TOYOTA_RAV4_PRIME.config.flags & ToyotaFlags.SECOC
    assert tfd.supported(secoc_cp())
    assert not tfd.supported(secoc_cp(flags=int(ToyotaFlags.TSS2)))
    assert not tfd.supported(secoc_cp(brand="honda"))
    assert not tfd.supported(None)

  def test_needs_openpilot_longitudinal(self):
    assert not tfd.supported(secoc_cp(openpilotLongitudinalControl=False))
    assert not tfd.supported(secoc_cp(passive=True))

  def test_capnp_car_params(self):
    cp = messaging.log_from_bytes(secoc_cp().to_bytes(), structs.car.CarParams)
    assert tfd.supported(cp)

  def test_option_defaults_off_and_round_trips(self, state_dir):
    assert not tfd.is_enabled()
    assert not tfd.active(secoc_cp())
    tfd.set_enabled(True)
    assert tfd.is_enabled() and tfd.active(secoc_cp())
    tfd.set_enabled(False)
    assert not tfd.is_enabled()

  def test_active_from_params(self, state_dir):
    params = Params()
    tfd.set_enabled(True)
    assert not tfd.active_from_params(params)
    params.put("CarParamsPersistent", secoc_cp().to_bytes(), block=True)
    assert tfd.active_from_params(params)
    tfd.set_enabled(False)
    assert not tfd.active_from_params(params)


class TestMapping(OpenpilotTestCase):
  def test_bars_map_to_personality(self):
    relaxed, standard, aggressive = (log.LongitudinalPersonality.relaxed, log.LongitudinalPersonality.standard,
                                     log.LongitudinalPersonality.aggressive)
    assert tfd.PERSONALITY_BY_GAP == {1: relaxed, 2: standard, 3: aggressive}

  def test_lead_distance_bars_never_presses(self):
    for gap, personality in tfd.PERSONALITY_BY_GAP.items():
      bars = tfd.lead_distance_bars(gap)
      # controlsd sends personality + 1, the Toyota controller presses until 4 - leadDistanceBars == gap
      assert bars == int(personality) + 1
      assert 4 - bars == gap
    assert tfd.lead_distance_bars(0) is None


class TestSync(OpenpilotTestCase):
  def test_first_reading_applied(self):
    params = Params()
    params.put("LongitudinalPersonality", int(log.LongitudinalPersonality.standard), block=True)
    ci = FakeCI()
    sync = tfd.ToyotaFollowDistance(ci, params)
    ci.receive(1)
    sync.update()
    assert wait_param(params, "LongitudinalPersonality", log.LongitudinalPersonality.relaxed) == log.LongitudinalPersonality.relaxed

  def test_changes_follow_gap(self):
    params = Params()
    ci = FakeCI()
    sync = tfd.ToyotaFollowDistance(ci, params)
    for gap in (3, 2, 1, 3):
      ci.receive(gap)
      sync.update()
      expected = tfd.PERSONALITY_BY_GAP[gap]
      assert wait_param(params, "LongitudinalPersonality", expected) == expected

  def test_ignores_missing_frames_and_invalid_gap(self):
    params = Params()
    params.put("LongitudinalPersonality", int(log.LongitudinalPersonality.standard), block=True)
    ci = FakeCI()
    sync = tfd.ToyotaFollowDistance(ci, params)
    ci.receive(None)
    ci.CS.pcm_follow_distance = 1  # stale value without a fresh frame
    sync.update()
    ci.receive(0)
    sync.update()
    assert params.get("LongitudinalPersonality") == log.LongitudinalPersonality.standard

  def test_manual_change_kept_until_gap_changes(self):
    params = Params()
    ci = FakeCI()
    sync = tfd.ToyotaFollowDistance(ci, params)
    ci.receive(2)
    sync.update()
    params.put("LongitudinalPersonality", int(log.LongitudinalPersonality.aggressive), block=True)
    ci.receive(2)
    sync.update()
    assert params.get("LongitudinalPersonality") == log.LongitudinalPersonality.aggressive

  def test_control_matches_dash_bars(self):
    ci = FakeCI()
    sync = tfd.ToyotaFollowDistance(ci, Params())
    msg = messaging.new_message('carControl')
    msg.carControl.hudControl.leadDistanceBars = 2
    CC = msg.as_reader().carControl

    ci.receive(1)
    out = sync.control(CC)
    assert out.hudControl.leadDistanceBars == 3
    assert CC.hudControl.leadDistanceBars == 2  # the SubMaster copy is untouched

    ci.receive(2)
    assert sync.control(CC) is CC

    ci.CS.pcm_follow_distance = 0  # unknown gap: leave carControl alone
    assert sync.control(CC) is CC


def rav4_prime_ci():
  CarInterface = interfaces[CAR.TOYOTA_RAV4_PRIME]
  CP = CarInterface.get_non_essential_params(CAR.TOYOTA_RAV4_PRIME)
  CP_SP = CarInterface.get_non_essential_params_sp(CP, CAR.TOYOTA_RAV4_PRIME)
  CI = CarInterface(CP, CP_SP)
  CI.CS.secoc_key = CI.CC.secoc_key = bytes(16)
  CI.update([(0, [])])
  CI.CS.out.cruiseState.enabled = True
  return CI


def car_control(lead_distance_bars: int):
  msg = messaging.new_message('carControl')
  msg.carControl.hudControl.leadDistanceBars = lead_distance_bars
  return msg.as_reader().carControl


class TestCarController(OpenpilotTestCase):
  """Run the real Toyota car controller with what card.py hands it."""

  def press_count(self, CI, CC) -> int:
    CC_SP = messaging.new_message('carControlSP').as_reader().carControlSP
    presses = 0
    for frame in range(60):
      CI.apply(CC, CC_SP, frame * 10_000_000)
      presses += int(bool(CI.CC.distance_button))
    return presses

  def test_stock_controller_presses_on_mismatch(self):
    CI = rav4_prime_ci()
    CI.CS.pcm_follow_distance = 1  # 3 bars on the dash, openpilot asks for 2
    assert tfd.supported(CI.CP)
    assert self.press_count(CI, car_control(2)) > 0

  def test_override_never_presses(self):
    CI = rav4_prime_ci()
    sync = tfd.ToyotaFollowDistance(CI, Params())
    for gap in (1, 2, 3):
      CI.CS.pcm_follow_distance = gap
      for asked in (1, 2, 3):
        assert self.press_count(CI, sync.control(car_control(asked))) == 0


class TestSunnylink(OpenpilotTestCase):
  def test_virtual_param_round_trip(self, state_dir):
    key = tfd.KEY
    assert virtual_params.is_virtual(key)
    assert virtual_params.get_bytes(key) == b"0"
    save_param_from_base64_encoded_string(key, base64.b64encode(b"1").decode())
    assert tfd.is_enabled() and virtual_params.get_bytes(key) == b"1"
    save_param_from_base64_encoded_string(key, base64.b64encode(b"0").decode())
    assert not tfd.is_enabled()

  def test_remote_personality_blocked_while_active(self, state_dir):
    params = Params()
    params.put("CarParamsPersistent", secoc_cp().to_bytes(), block=True)
    params.put("LongitudinalPersonality", int(log.LongitudinalPersonality.relaxed), block=True)
    standard = base64.b64encode(str(int(log.LongitudinalPersonality.standard)).encode()).decode()

    tfd.set_enabled(True)
    try:
      save_param_from_base64_encoded_string("LongitudinalPersonality", standard)
      raise AssertionError("expected the personality write to be refused")
    except ValueError:
      pass
    assert params.get("LongitudinalPersonality") == log.LongitudinalPersonality.relaxed

    tfd.set_enabled(False)
    save_param_from_base64_encoded_string("LongitudinalPersonality", standard)
    assert params.get("LongitudinalPersonality") == log.LongitudinalPersonality.standard
