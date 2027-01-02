"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.sunnypilot.widgets.option_control import OptionControlSP


class HighwayAccSpeedControlSP(OptionControlSP):
  """A highway ACC speed in the sunnypilot option style. It's always in km/h and isn't stored in Params."""
  def __init__(self, speeds: range, get_speed: Callable[[], int], set_speed: Callable[[int], None]):
    self._get_speed = get_speed
    self._set_speed = set_speed
    super().__init__("", speeds[0], speeds[-1], speeds.step, label_callback=lambda speed: f"{speed} " + tr("km/h"))

  def _load_value(self) -> int:
    return self._get_speed()

  def _update_state(self):
    super()._update_state()
    self.current_value = self._get_speed()  # the other speed and sunnylink can change it too

  def set_value(self, value: int):
    if self.min_value <= value <= self.max_value and value != self.current_value:
      self._set_speed(value)
      self.current_value = self._get_speed()
