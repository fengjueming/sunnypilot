"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import tempfile
from unittest.mock import patch

import numpy as np

from openpilot.cereal import custom, log
from opendbc.car.honda.interface import CarInterface
from opendbc.car.honda.values import CAR
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from opendbc.car.structs import car
from openpilot.common.constants import CV
from openpilot.common.parameterized import parameterized
from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings
from openpilot.sunnypilot.selfdrive.controls.lib.highway_acc import FALL_JERK, RISE_JERK, SETTINGS_INTERVAL, HighwayAcc

PlanSource = log.LongitudinalPlan.LongitudinalPlanSource


def kph(v: float) -> float:
  return v * CV.KPH_TO_MS


def make_sm(v_ego, a_e2e=0., stop_e2e=False, v_cruise_kph=120., lead=None, force_decel=False, engaged=True):
  v_ego = float(v_ego)
  model = log.ModelDataV2()
  model.action.desiredAcceleration = float(a_e2e)
  model.action.shouldStop = stop_e2e
  radar = log.RadarState()
  leads = model.init('leadsV3', len(ModelConstants.LEAD_T_OFFSETS))
  if lead is not None:
    d_rel, v_lead, a_lead = (float(x) for x in lead)
    radar.leadOne = log.RadarState.LeadData(dRel=d_rel, vRel=v_lead - v_ego, vLead=v_lead, aLeadK=a_lead, aLeadTau=0.3, modelProb=1., present=True)
    for l in leads:
      l.prob = 1.
      l.t = ModelConstants.LEAD_T_IDXS
      l.v = [max(v_lead + a_lead * t, 0.) for t in ModelConstants.LEAD_T_IDXS]
      l.a = [a_lead if v > 0. else 0. for v in l.v]
  return {
    'radarState': radar,
    'modelV2': model,
    'carState': car.CarState(vEgo=v_ego, standstill=v_ego < 0.01, vCruise=v_cruise_kph),
    'controlsState': log.ControlsState(longControlState=LongCtrlState.pid if engaged else LongCtrlState.off, forceDecel=force_decel),
    'selfdriveState': log.SelfdriveState(personality=log.LongitudinalPersonality.standard),
    'vehicleParameters': log.VehicleParameters(),
    'carControl': car.CarControl(),
    'carStateSP': custom.CarStateSP(),
    'liveMapDataSP': custom.LiveMapDataSP(),
    'gpsLocation': log.GpsLocationData(),
  }


def make_planner(v_ego, highway_acc=True, openpilot_longitudinal=True):
  CP = CarInterface.get_non_essential_params(CAR.HONDA_CIVIC)
  CP_SP = CarInterface.get_non_essential_params_sp(CP, CAR.HONDA_CIVIC)
  CP.openpilotLongitudinalControl = openpilot_longitudinal
  planner = LongitudinalPlanner(CP, CP_SP, init_v=v_ego)
  if not highway_acc:
    planner.highway_acc = HighwayAcc(False, DT_MDL)  # upstream's plan
  planner.update(make_sm(v_ego, a_e2e=5., engaged=False))
  return planner


def step(planner, v_ego, **kwargs):
  planner.update(make_sm(v_ego, **kwargs))
  return float(planner.output_a_target), planner.output_should_stop, planner.mpc.source


class HighwayAccTestCase(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    state_dir = tempfile.TemporaryDirectory()
    self.addCleanup(state_dir.cleanup)
    for name, value in (("STATE_DIR", state_dir.name), ("_current", highway_acc_settings.DEFAULT), ("_stamp", None)):
      patcher = patch.object(highway_acc_settings, name, value)
      patcher.start()
      self.addCleanup(patcher.stop)
    highway_acc_settings.set_enabled(True)


class TestHighwayAccState(HighwayAccTestCase):
  def _state(self, *speeds, available=True):
    acc = HighwayAcc(available, DT_MDL)
    return [acc.update(kph(v), 0., False) for v in speeds]

  def test_hysteresis(self):
    speeds = [60, 75, 80, 80.1, 80, 75, 70, 69.9, 70, 75, 80, 80.1]
    self.assertEqual(self._state(*speeds), [False, False, False, True, True, True, True, False, False, False, False, True])

  def test_needs_openpilot_longitudinal(self):
    self.assertEqual(self._state(60, 90, 120, available=False), [False] * 3)

  def test_off_by_default(self):
    self.assertFalse(highway_acc_settings.DEFAULT.enabled)
    highway_acc_settings.set_enabled(False)
    self.assertEqual(self._state(60, 90, 120), [False] * 3)
    acc = HighwayAcc(True, DT_MDL)
    for v in (60, 90, 120, 60):
      acc.update(kph(v), 0., False)
      for a_target in (ACCEL_MIN - 1., 0., ACCEL_MAX):  # untouched, even what the plan clips later
        self.assertEqual((acc.limit_e2e(a_target), acc.limit_output(a_target)), (a_target, a_target))

  def test_speeds_from_settings(self):
    highway_acc_settings.set_enter_speed(100)
    highway_acc_settings.set_exit_speed(90)
    self.assertEqual(self._state(85, 100, 100.1, 90, 89.9, 95), [False, False, True, True, False, False])

  def test_settings_apply_while_driving(self):
    acc = HighwayAcc(True, DT_MDL)
    frames = round(SETTINGS_INTERVAL / DT_MDL)

    def run(speed):
      for _ in range(frames):
        acc.update(kph(speed), 0., False)
      return acc.active

    self.assertTrue(run(85))
    highway_acc_settings.set_enabled(False)
    self.assertFalse(run(75))  # also between the two speeds
    highway_acc_settings.set_enabled(True)
    self.assertFalse(run(75))
    self.assertTrue(run(85))
    highway_acc_settings.set_exit_speed(90)
    self.assertFalse(run(85))
    highway_acc_settings.set_exit_speed(50)
    highway_acc_settings.set_enter_speed(60)
    self.assertTrue(run(65))

  @parameterized.expand([(69., False), (75., False), (80., False), (80.1, True), (120., True)])
  def test_reset_goes_by_current_speed(self, speed, expected):
    acc = HighwayAcc(True, DT_MDL)
    acc.update(kph(100), 0., False)
    self.assertTrue(acc.active)
    self.assertEqual(acc.update(kph(speed), -2., True), expected)
    # no ramp left over from before the reset, or started by it
    self.assertEqual((acc.limit_e2e(ACCEL_MIN), acc.limit_output(ACCEL_MAX)), (ACCEL_MIN, ACCEL_MAX))

  def test_limits_never_reduce_braking(self):
    rng = np.random.default_rng(0)
    acc = HighwayAcc(True, DT_MDL)
    for v, a_prev, a in zip(rng.uniform(60, 90, 2000), rng.uniform(ACCEL_MIN, ACCEL_MAX, 2000), rng.uniform(ACCEL_MIN, ACCEL_MAX, 2000), strict=True):
      acc.update(kph(v), a_prev, False)
      self.assertLessEqual(acc.limit_output(a), a)

  def test_ramps_end(self):
    acc = HighwayAcc(True, DT_MDL)
    acc.update(kph(90), ACCEL_MIN, False)
    for _ in range(round((ACCEL_MAX - ACCEL_MIN) / RISE_JERK / DT_MDL) + 1):
      acc.update(kph(90), 0., False)
    self.assertEqual(acc.limit_output(ACCEL_MAX), ACCEL_MAX)
    acc.update(kph(60), ACCEL_MAX, False)
    for _ in range(round((ACCEL_MAX - ACCEL_MIN) / FALL_JERK / DT_MDL) + 1):
      acc.update(kph(60), 0., False)
    self.assertEqual(acc.limit_e2e(ACCEL_MIN), ACCEL_MIN)


class TestHighwayAccPlan(HighwayAccTestCase):
  @parameterized.expand([(-3., False), (-0.5, False), (0., True), (-3., True)])
  def test_model_ignored_at_highway_speed(self, a_e2e, stop_e2e):
    v_ego = kph(100)
    planner, no_model = make_planner(v_ego), make_planner(v_ego)
    for _ in range(100):
      out = step(planner, v_ego, a_e2e=a_e2e, stop_e2e=stop_e2e)
      self.assertEqual(out, step(no_model, v_ego, a_e2e=5.))
      self.assertFalse(out[1])
    self.assertGreater(out[0], 0.5)  # still below the set speed, so it speeds up

  def test_model_used_without_openpilot_longitudinal(self):
    planner = make_planner(kph(100), openpilot_longitudinal=False)
    self.assertFalse(planner.highway_acc.update(kph(100), 0., False))

  def test_same_as_upstream_when_off(self):
    highway_acc_settings.set_enabled(False)
    rng = np.random.default_rng(2)
    planner, upstream = make_planner(kph(50)), make_planner(kph(50), highway_acc=False)
    for i in range(400):
      kwargs = {'a_e2e': rng.uniform(-4., 2.5), 'stop_e2e': bool(rng.random() < 0.1), 'engaged': i % 100 != 0,
                'lead': (rng.uniform(10, 80), rng.uniform(0, 35), rng.uniform(-3, 2)) if i % 50 < 25 else None}
      v_ego = kph(70 + 60 * np.sin(i / 20))
      self.assertEqual(step(planner, v_ego, **kwargs), step(upstream, v_ego, **kwargs))

  def test_smooth_when_toggled(self):
    v_ego = kph(100)
    planner = make_planner(v_ego)
    accels = []
    for enabled in (True, False, True):
      highway_acc_settings.set_enabled(enabled)
      accels += [step(planner, v_ego, a_e2e=-1.)[0] for _ in range(120)]
      self.assertEqual(planner.highway_acc.active, enabled)
      self.assertEqual(accels[-1] > 0.5, enabled)
    steps = np.diff(accels[60:])
    self.assertLessEqual(steps.max(), RISE_JERK * DT_MDL + 1e-6)
    self.assertGreaterEqual(steps.min(), -FALL_JERK * DT_MDL - 1e-6)

  @parameterized.expand([("lead_brakes", True, False), ("force_decel", False, True), ("both", True, True)])
  def test_braking_same_as_upstream(self, _, lead_brakes, force_decel):
    # the model asks for more than the others here, so upstream's plan is the lead MPC and cruise alone
    plans = []
    for highway_acc in (True, False):
      v_ego = v_lead = kph(110)
      d_rel = 50.
      planner = make_planner(v_ego, highway_acc)
      outputs = []
      for i in range(120):
        a_lead = -6. if lead_brakes and i > 20 and v_lead > 0. else 0.
        v_lead = max(v_lead + a_lead * DT_MDL, 0.)
        out = step(planner, v_ego, a_e2e=5., lead=(d_rel, v_lead, a_lead), force_decel=force_decel and i > 20)
        outputs.append(out)
        v_ego = max(v_ego + out[0] * DT_MDL, 0.)
        d_rel = max(d_rel + (v_lead - v_ego) * DT_MDL, 0.)
      plans.append(outputs)
    self.assertEqual(plans[0], plans[1])
    self.assertLess(min(a for a, _, _ in plans[0]), -3. if lead_brakes else -1.)

  def test_braking_not_delayed_during_switch(self):
    # the model held the car back right up to the switch, then the lead brakes hard
    v_ego, lead = kph(81), (30., kph(81), 0.)
    planner = make_planner(kph(79))
    for _ in range(40):
      step(planner, kph(79), a_e2e=-1., lead=lead)
    step(planner, v_ego, a_e2e=-1., lead=lead)
    self.assertTrue(planner.highway_acc.active)
    accels = [step(planner, v_ego, a_e2e=-1., lead=(25., kph(40), -6.))[0] for _ in range(20)]
    self.assertLess(accels[0], -1.)
    self.assertLess(min(accels), -3.)
    self.assertIn(planner.mpc.source, (PlanSource.lead0, PlanSource.lead1))

  def test_same_as_upstream_below_exit_speed(self):
    rng = np.random.default_rng(1)
    planner, upstream = make_planner(kph(50)), make_planner(kph(50), highway_acc=False)
    for i in range(400):
      kwargs = {'a_e2e': rng.uniform(-3.5, 2.), 'stop_e2e': bool(rng.random() < 0.1), 'engaged': i % 100 != 0,
                'lead': (rng.uniform(10, 80), rng.uniform(0, 25), rng.uniform(-3, 2)) if i % 50 < 25 else None}
      v_ego = kph(35 + 34.9 * np.sin(i / 20))
      self.assertEqual(step(planner, v_ego, **kwargs), step(upstream, v_ego, **kwargs))

  def test_smooth_when_model_is_left_out(self):
    planner = make_planner(kph(79))
    for _ in range(60):
      last, _, source = step(planner, kph(79), a_e2e=-1.)
    self.assertEqual(source, PlanSource.e2e)
    accels = [last] + [step(planner, kph(81), a_e2e=-1.)[0] for _ in range(120)]
    steps = np.diff(accels)
    self.assertLessEqual(steps.max(), RISE_JERK * DT_MDL + 1e-6)
    self.assertGreaterEqual(steps.min(), -1e-3)
    self.assertGreater(accels[-1], 0.5)

  def test_smooth_when_model_comes_back(self):
    planner = make_planner(kph(81))
    for _ in range(100):
      last, _, _ = step(planner, kph(81), a_e2e=-2.)
    self.assertGreater(last, 0.5)
    accels = [last] + [step(planner, kph(69), a_e2e=-2.)[0] for _ in range(60)]
    self.assertGreaterEqual(np.diff(accels).min(), -FALL_JERK * DT_MDL - 1e-6)
    self.assertAlmostEqual(accels[-1], -2., places=5)
