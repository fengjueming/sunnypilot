"""RAV4 Prime: keep the driver's dashboard LDA settings in the LKAS_HUD openpilot sends.

openpilot replaces the camera's LKAS_HUD with fixed setting bits, so the dashboard shows the
wrong LDA sensitivity, alert method and centre tracing, and its menu cannot change them.
The camera still receives the menu's commands, so copy those bits from its own LKAS_HUD.
The bits were found by toggling each menu item on a RAV4 Prime while logging CAN.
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


def active(CP: structs.CarParams) -> bool:
  return CP.brand == "toyota" and CP.carFingerprint == CAR.TOYOTA_RAV4_PRIME and not CP.passive


def merge(sent: bytes, stock: bytes) -> bytes:
  out = bytearray(sent)
  for i, mask in SETTING_BITS.items():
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
    """Put the camera's setting bits into the LKAS_HUD about to be sent; until it is seen, send as is."""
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
