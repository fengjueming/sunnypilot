"""RAV4 Prime: keep the driver's dashboard LDA settings in the LKAS_HUD openpilot sends.

openpilot replaces the camera's LKAS_HUD with fixed setting bits, so the dashboard shows the
wrong LDA sensitivity, alert method and centre tracing, and its menu cannot change them.
The camera still receives the menu's commands, so copy those bits from its own LKAS_HUD, along with
a few fixed bits the dashboard needs. The bits were found by toggling each menu item on a RAV4 Prime
while logging CAN.
"""
from collections.abc import Iterable

from opendbc.car import structs
from opendbc.car.toyota.values import CAR

LKAS_HUD = 0x412
CAMERA_BUS = 2
CAR_BUS = 0

# byte index -> bits that follow the camera
SETTING_BITS = {
  2: 0x06,  # LDA_SENSITIVITY: 1 high, 2 standard
  5: 0x05,  # alert method: 0x01 steering vibration, 0x04 buzzer (0x04 is the DBC's SET_ME_X01)
  7: 0x10,  # centre tracing on (in the DBC's SET_ME_X02)
}
# Undocumented bits the camera always sends (0x0f, 0x10, 0x01 on this car) and openpilot sends as 0x00, 0x00, 0x02.
# No menu item changes them; without them the dashboard shows no alert method.
FIXED_BITS = {
  3: 0x0F,
  4: 0x10,
  7: 0x03,  # low bits of SET_ME_X02
}
FOLLOW_BITS = {i: SETTING_BITS.get(i, 0) | FIXED_BITS.get(i, 0) for i in sorted(SETTING_BITS.keys() | FIXED_BITS.keys())}


def active(CP: structs.CarParams) -> bool:
  return CP.brand == "toyota" and CP.carFingerprint == CAR.TOYOTA_RAV4_PRIME and not CP.passive


def merge(sent: bytes, stock: bytes) -> bytes:
  out = bytearray(sent)
  for i, mask in FOLLOW_BITS.items():
    out[i] = (out[i] & ~mask & 0xFF) | (stock[i] & mask)
  return bytes(out)


class LkasHudSettings:
  def __init__(self):
    self.stock: bytes | None = None

  def update(self, can_list: Iterable) -> None:
    """Remember the camera's latest LKAS_HUD."""
    for _, frames in can_list:
      for addr, dat, src in frames:
        if addr == LKAS_HUD and src == CAMERA_BUS and len(dat) == 8:
          self.stock = bytes(dat)

  def apply(self, can_sends: list) -> list:
    """Put the camera's setting and fixed bits into the LKAS_HUD about to be sent; until it is seen, send as is."""
    if self.stock is None:
      return can_sends
    out = []
    for msg in can_sends:
      addr, dat, bus = msg
      if addr == LKAS_HUD and bus == CAR_BUS and len(dat) == 8:
        dat = merge(dat, self.stock)
        msg = msg._replace(dat=dat) if hasattr(msg, "_replace") else (addr, dat, bus)
      out.append(msg)
    return out
