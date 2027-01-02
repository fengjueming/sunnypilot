"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Leaves the driving model's acceleration and stop request out of the longitudinal plan at highway speed,
so only the lead MPC and the cruise speed control the car. Off unless turned on in the settings.
"""
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings

SETTINGS_INTERVAL = 1.  # s, how often to look for changed settings

# m/s^3, how fast a switch may move the target
RISE_JERK = 1.0  # the model is left out while it was holding the car back
FALL_JERK = 2.0  # the model comes back wanting less than the current target


class HighwayAcc:
  def __init__(self, available: bool, dt: float):
    self.available = available  # needs openpilot longitudinal
    self.dt = dt
    self.frame = 0
    self._read_settings()
    self.active = False
    # Both ramps start at the target from before the switch and run until they can't bind anymore
    self.ceiling = ACCEL_MAX  # caps the plan after the model is left out
    self.floor = ACCEL_MIN  # limits only the model's braking after it comes back

  def _read_settings(self) -> None:
    settings = highway_acc_settings.get()
    self.enabled = self.available and settings.enabled
    self.enter_speed = settings.enter_speed * CV.KPH_TO_MS  # above this the model is left out
    self.exit_speed = settings.exit_speed * CV.KPH_TO_MS  # below this the model is back in

  def update(self, v_ego: float, a_target_prev: float, reset: bool) -> bool:
    """a_target_prev is the plan's target from the last frame. Returns whether the model is left out."""
    self.frame += 1
    if self.frame % round(SETTINGS_INTERVAL / self.dt) == 0:
      self._read_settings()

    if reset:
      self.active = False
      self.ceiling = ACCEL_MAX
      self.floor = ACCEL_MIN

    was_active = self.active
    if not self.enabled or v_ego < self.exit_speed:
      self.active = False
    elif v_ego > self.enter_speed:
      self.active = True

    if self.active != was_active and not reset:
      if self.active:
        self.ceiling = a_target_prev
        self.floor = ACCEL_MIN
      else:
        self.floor = a_target_prev

    self.ceiling = min(self.ceiling + RISE_JERK * self.dt, ACCEL_MAX)
    self.floor = max(self.floor - FALL_JERK * self.dt, ACCEL_MIN)
    return self.active

  def limit_e2e(self, a_target_e2e: float) -> float:
    return max(a_target_e2e, self.floor) if self.floor > ACCEL_MIN else a_target_e2e

  def limit_output(self, a_target: float) -> float:
    return min(a_target, self.ceiling)  # only ever lowers the target, so braking is never delayed
