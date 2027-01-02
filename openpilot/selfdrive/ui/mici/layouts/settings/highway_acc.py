from collections.abc import Callable

from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedPicker, SpeedScroller
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr


class HighwayAccSpeedPicker(InitialCruiseSpeedPicker):
  """The initial max speed picker for a highway ACC speed, which is always in km/h"""
  def __init__(self, speeds: range, get_speed: Callable[[], int], set_speed: Callable[[int], None]):
    super().__init__(lambda: None, lambda change_callback: SpeedScroller(change_callback, lambda: (list(speeds), speeds.index(get_speed())), set_speed))

  def show_event(self):
    super().show_event()
    self._unit_label.set_text(tr("KPH"))


class HighwayAccSpeedButton(BigButton):
  def __init__(self, text: str, side: str, speeds: range, get_speed: Callable[[], int], set_speed: Callable[[int], None], *, description: str):
    super().__init__(text, " ", description=description, icon=gui_app.texture("icons_mici/longitudinal/speed_dial.png", 75, 64))
    self._side = side  # above or below
    self._get_speed = get_speed
    self._picker = HighwayAccSpeedPicker(speeds, get_speed, set_speed)
    self.set_click_callback(lambda: gui_app.push_widget(self._picker))

  def _get_label_font_size(self):
    return 42

  def _update_state(self):
    super()._update_state()
    # the other speed and sunnylink can change it too
    value = f"{self._side} {self._get_speed()} " + tr("kph")
    if self.value != value:
      self.set_value(value)
