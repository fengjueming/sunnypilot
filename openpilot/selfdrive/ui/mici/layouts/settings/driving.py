from openpilot.cereal import log

from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigParamControl, BigMultiParamToggle, BigMultiToggle, BigToggle
from openpilot.system.ui.lib.application import gui_app
from openpilot.selfdrive.ui.layouts.settings.common import restart_needed_callback
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.mici.layouts.settings.highway_acc import HighwayAccSpeedButton
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton
from openpilot.sunnypilot.selfdrive.car import toyota_follow_distance
from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings
from openpilot.sunnypilot.selfdrive.ui import camera_view

PERSONALITY_TO_INT = log.LongitudinalPersonality.schema.enumerants


class DrivingLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()

    self._personality_toggle = BigMultiParamToggle("driving personality", "LongitudinalPersonality", ["aggressive", "standard", "relaxed"],
                                                   description="Standard is recommended.\n" +
                                                               "Aggressive follows closer, with firmer gas and braking.\n" +
                                                               "Relaxed follows at the same distance as Standard, with gentler acceleration.\n" +
                                                               "Use the steering wheel distance button on supported cars.")
    self._factory_gap_enabled = toyota_follow_distance.is_enabled()
    self._factory_gap_toggle = BigToggle("match dash distance", initial_state=self._factory_gap_enabled,
                                         toggle_callback=self._on_factory_gap_toggled,
                                         description="Use the steering wheel distance button to pick the driving personality.\n" +
                                                     "3 bars: relaxed, 2 bars: standard, 1 bar: aggressive.")
    self._factory_gap_toggle.set_visible(lambda: toyota_follow_distance.supported(ui_state.CP))
    self._factory_gap_toggle.set_enabled(lambda: not ui_state.engaged)
    # The factory gap picks the personality while the option is on
    self._personality_toggle.set_enabled(lambda: not (self._factory_gap_enabled and toyota_follow_distance.supported(ui_state.CP)))
    self._initial_cruise_speed = InitialCruiseSpeedButton()
    self._initial_cruise_speed.set_visible(lambda: ui_state.CP is not None and ui_state.has_longitudinal_control and not ui_state.CP.pcmCruise)
    self._highway_acc_toggle = BigToggle("highway ACC", initial_state=highway_acc_settings.get().enabled,
                                         toggle_callback=highway_acc_settings.set_enabled,
                                         description="At highway speed, only follow the car ahead and your max speed.\n" +
                                                     "It may not slow for toll gates, sharp exits or stopped traffic.\n" +
                                                     "Be ready to brake.")
    self._highway_acc_toggle.set_visible(lambda: ui_state.has_longitudinal_control)
    self._highway_acc_enter_speed = HighwayAccSpeedButton("highway ACC on", "above", highway_acc_settings.ENTER_SPEEDS,
                                                          lambda: highway_acc_settings.get().enter_speed, highway_acc_settings.set_enter_speed,
                                                          description="Highway ACC starts above this speed.\n" +
                                                                      "The off speed stays at least 5 kph lower.")
    self._highway_acc_exit_speed = HighwayAccSpeedButton("highway ACC off", "below", highway_acc_settings.EXIT_SPEEDS,
                                                         lambda: highway_acc_settings.get().exit_speed, highway_acc_settings.set_exit_speed,
                                                         description="Highway ACC stops below this speed.\n" +
                                                                     "The on speed stays at least 5 kph higher.")
    for speed_button in (self._highway_acc_enter_speed, self._highway_acc_exit_speed):
      speed_button.set_visible(lambda: ui_state.has_longitudinal_control and highway_acc_settings.get().enabled)
    self._camera_view_toggle = BigMultiToggle("camera view", camera_view.OPTIONS, select_callback=camera_view.put,
                                              description="Choose the camera shown while driving. This doesn't change how sunnypilot drives.\n" +
                                                          "Auto shows wide at low speed when sunnypilot controls gas and brakes.")
    self._camera_view_toggle.set_value(camera_view.get())
    ldw_toggle = BigParamControl("lane departure warnings", "IsLdwEnabled",
                                 description="Warn when you drift across a detected lane line.\n" +
                                             "Only above 31 mph (50 km/h), with no turn signal.")
    always_on_dm_toggle = BigParamControl("always-on driver monitor", "AlwaysOnDM", description="Monitor the driver even when sunnypilot is not engaged.")
    enable_openpilot = BigParamControl("enable sunnypilot", "OpenpilotEnabledToggle", toggle_callback=restart_needed_callback,
                                       description="Enable to use sunnypilot driver assistance.\n" +
                                                   "Disable to use your car's stock driver assistance.")


    self._scroller.add_widgets([
      self._personality_toggle,
      self._factory_gap_toggle,
      self._initial_cruise_speed,
      self._highway_acc_toggle,
      self._highway_acc_enter_speed,
      self._highway_acc_exit_speed,
      self._camera_view_toggle,
      always_on_dm_toggle,
      ldw_toggle,
      enable_openpilot,
    ])

    # Toggle lists
    self._refresh_toggles = (
      ("IsLdwEnabled", ldw_toggle),
      ("AlwaysOnDM", always_on_dm_toggle),
      ("OpenpilotEnabledToggle", enable_openpilot),
    )

    enable_openpilot.set_enabled(lambda: not ui_state.engaged)
    always_on_dm_toggle.set_enabled(not ui_state.params.get_bool("AlwaysOnDMLock"))

    if ui_state.params.get_bool("ShowDebugInfo"):
      gui_app.set_show_touches(True)
      gui_app.set_show_fps(True)

    ui_state.add_engaged_transition_callback(self._update_toggles)

  def _update_state(self):
    super()._update_state()

    # sunnylink can change it too
    if self._camera_view_toggle.value != camera_view.get():
      self._camera_view_toggle.set_value(camera_view.get())
    self._highway_acc_toggle.set_checked(highway_acc_settings.get().enabled)

    if ui_state.sm.updated["selfdriveState"]:
      personality = PERSONALITY_TO_INT[ui_state.sm["selfdriveState"].personality]
      if personality != ui_state.personality and ui_state.started:
        self._personality_toggle.set_value(self._personality_toggle._options[personality])
      ui_state.personality = personality

  def _on_factory_gap_toggled(self, checked: bool):
    toyota_follow_distance.set_enabled(checked)
    self._factory_gap_enabled = checked
    ui_state.params.put_bool("OnroadCycleRequested", True)

  def show_event(self):
    super().show_event()
    self._update_toggles()

  def _update_toggles(self):
    ui_state.update_params()
    self._initial_cruise_speed.refresh()

    if ui_state.CP is not None:
      self._personality_toggle.set_visible(ui_state.has_longitudinal_control)

    # Refresh toggles from params to mirror external changes (sunnylink)
    self._factory_gap_enabled = toyota_follow_distance.is_enabled()
    self._factory_gap_toggle.set_checked(self._factory_gap_enabled)
    for key, item in self._refresh_toggles:
      item.set_checked(ui_state.params.get_bool(key))
