"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Toyota SecOC: drive the longitudinal personality from the factory following distance.

The RAV4 Prime, Sienna and Yaris (SecOC) set the gap with the steering wheel distance button and show it on the dashboard,
but don't act on openpilot's distance button presses. With this option on, the factory gap picks the personality
(3 bars -> relaxed, 2 -> standard, 1 -> aggressive) and openpilot stops pressing the button, all from card.py without
changing opendbc: the CarControl handed to the car controller asks for the bars already shown, so it never presses.
"""
import os

from opendbc.car import Bus
from opendbc.car.structs import car
from opendbc.car.toyota.values import ToyotaFlags
from openpilot.cereal import log, messaging

KEY = "ToyotaFactoryFollowDistance"

# New Params keys need the params library rebuilt, which prebuilt branches can't do, so the option lives in a plain file.
# sunnylinkd serves it as a virtual BOOL param under KEY.
STATE_DIR = "/data/sunnypilot_extra_params"

# PCM_FOLLOW_DISTANCE: 1 = far (3 bars), 2 = medium (2 bars), 3 = close (1 bar)
PERSONALITY_BY_GAP = {
  1: log.LongitudinalPersonality.relaxed,
  2: log.LongitudinalPersonality.standard,
  3: log.LongitudinalPersonality.aggressive,
}


def _path() -> str:
  return os.path.join(STATE_DIR, KEY)


def is_enabled() -> bool:
  try:
    with open(_path()) as f:
      return f.read().strip() == "1"
  except OSError:
    return False


def set_enabled(enabled: bool) -> None:
  os.makedirs(STATE_DIR, exist_ok=True)
  tmp = _path() + ".tmp"
  with open(tmp, "w") as f:
    f.write("1" if enabled else "0")
    f.flush()
    os.fsync(f.fileno())
  os.replace(tmp, _path())


def supported(CP) -> bool:
  """Toyota SecOC with openpilot longitudinal. CP may be capnp or structs."""
  return (CP is not None and CP.brand == "toyota" and bool(CP.flags & ToyotaFlags.SECOC) and
          bool(CP.openpilotLongitudinalControl) and not CP.passive)


def active(CP) -> bool:
  return supported(CP) and is_enabled()


def active_from_params(params) -> bool:
  """active() for processes without CarParams in hand, from the last car seen."""
  if not is_enabled():
    return False
  cp_bytes = params.get("CarParams") or params.get("CarParamsPersistent")
  if cp_bytes is None:
    return False
  return supported(messaging.log_from_bytes(cp_bytes, car.CarParams))


def lead_distance_bars(gap: int) -> int | None:
  """The hudControl.leadDistanceBars the Toyota car controller treats as already reached for this factory gap."""
  return 4 - gap if gap in PERSONALITY_BY_GAP else None


class ToyotaFollowDistance:
  def __init__(self, CI, params):
    self.CS = CI.CS
    self.parser = CI.can_parsers[Bus.pt]
    self.params = params
    self.personality: int | None = None

  def gap(self) -> int:
    return int(self.CS.pcm_follow_distance)

  def update(self) -> None:
    """Call after CI.update(): writes LongitudinalPersonality when the factory gap changes."""
    # Only trust a gap received in this CAN batch: vl keeps the last value when the PCM frame stops arriving
    if not self.parser.vl_all["PCM_CRUISE_2"]["PCM_FOLLOW_DISTANCE"]:
      return
    personality = PERSONALITY_BY_GAP.get(self.gap())
    if personality is None or personality == self.personality:
      return
    # The car remembers its gap across starts, so the first reading is applied too, unless it already matches
    if self.personality is not None or personality != self.params.get("LongitudinalPersonality", return_default=True):
      self.params.put("LongitudinalPersonality", personality)
    self.personality = personality

  def control(self, CC):
    """Return CC with leadDistanceBars matching the factory gap, so the car controller never presses the distance button."""
    bars = lead_distance_bars(self.gap())
    if bars is None or CC.hudControl.leadDistanceBars == bars:
      return CC
    # The carControl from SubMaster is read-only: edit a copy, then hand back a reader like the one we got,
    # since car controllers call as_builder() on its fields (a builder has no as_builder)
    builder = CC.as_builder()
    builder.hudControl.leadDistanceBars = bars
    return builder.as_reader()

