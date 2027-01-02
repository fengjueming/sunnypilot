"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Leaves the driving model's acceleration and stop request out of the longitudinal plan at highway speed,
so only the lead MPC and the cruise speed control the car.
"""
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from openpilot.common.constants import CV

ENTER_SPEED = 80. * CV.KPH_TO_MS  # above this the model is left out
EXIT_SPEED = 70. * CV.KPH_TO_MS  # below this the model is back in

# m/s^3, how fast a switch may move the target
RISE_JERK = 1.0  # the model is left out while it was holding the car back
FALL_JERK = 2.0  # the model comes back wanting less than the current target


class HighwayAcc:
  def __init__(self, enabled: bool, dt: float):
    self.enabled = enabled
    self.dt = dt
    self.active = False
    # Both ramps start at the target from before the switch and run until they can't bind anymore
    self.ceiling = ACCEL_MAX  # caps the plan after the model is left out
    self.floor = ACCEL_MIN  # limits only the model's braking after it comes back

  def update(self, v_ego: float, a_target_prev: float, reset: bool) -> bool:
    """a_target_prev is the plan's target from the last frame. Returns whether the model is left out."""
    if reset:
      self.active = False
      self.ceiling = ACCEL_MAX
      self.floor = ACCEL_MIN

    was_active = self.active
    if v_ego > ENTER_SPEED:
      self.active = self.enabled
    elif v_ego < EXIT_SPEED:
      self.active = False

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
    return max(a_target_e2e, self.floor)

  def limit_output(self, a_target: float) -> float:
    return min(a_target, self.ceiling)  # only ever lowers the target, so braking is never delayed
