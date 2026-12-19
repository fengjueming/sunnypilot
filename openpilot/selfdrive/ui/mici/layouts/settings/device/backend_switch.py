"""Switching between comma connect and Konik, which takes a reboot."""
from collections.abc import Callable

from openpilot.selfdrive.ui.mici.widgets.button import BigButton, GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationCircleButton
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.sunnypilot.system.konik_api import is_konik_enabled, set_konik_enabled


class KonikRebootConfirmPage(NavScroller):
  def __init__(self, enable: bool, on_confirm: Callable[[], None]):
    super().__init__()

    accept = BigConfirmationCircleButton("reboot now",
                                         gui_app.texture("icons_mici/setup/driver_monitoring/dm_check.png", 64, 64),
                                         lambda: self.dismiss(on_confirm))

    self._scroller.add_widgets([
      GreyBigButton("use konik api" if enable else "use comma api", "scroll to continue",
                    gui_app.texture("icons_mici/setup/warning.png", 64, 64)),
      GreyBigButton("", "Reboot required for changes to take effect."),
      accept,
    ])


def confirm_backend_switch(enable: bool) -> None:
  """Ask to reboot, then switch the backend. The manager switches the DongleId on the next boot."""
  def do_switch():
    set_konik_enabled(enable)
    ui_state.params.put_bool("DoReboot", True, block=True)

  gui_app.push_widget(KonikRebootConfirmPage(enable, do_switch))


class BackendSwitchButton(BigButton):
  """Switch between comma connect and Konik from the pairing page."""

  def __init__(self):
    # The saved choice, which differs from the backend in use only until the reboot
    konik = is_konik_enabled()
    super().__init__("switch to\ncomma connect" if konik else "switch to\nkonik", "reboots device",
                     icon=gui_app.texture("icons_mici/settings/comma_icon.png", 33, 60))
    self.set_enabled(lambda: ui_state.is_offroad())
    self.set_click_callback(lambda: confirm_backend_switch(not konik))
