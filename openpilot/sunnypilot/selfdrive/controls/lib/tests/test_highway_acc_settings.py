"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import json
import os
import subprocess
import sys
import tempfile

from openpilot.common.params import ParamKeyType
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings as settings
from openpilot.sunnypilot.sunnylink.athena import sunnylinkd


def state_dir(monkeypatch):
  with tempfile.TemporaryDirectory() as d:
    monkeypatch.setattr(settings, "STATE_DIR", os.path.join(d, "params"))
    monkeypatch.setattr(settings, "_current", settings.DEFAULT)
    monkeypatch.setattr(settings, "_stamp", None)
    yield settings.STATE_DIR


def reload():
  settings._current, settings._stamp = settings.DEFAULT, None
  return settings.get()


class TestHighwayAccSettings(OpenpilotTestCase):
  def test_defaults(self, state_dir):
    assert settings.get() == (False, 80, 70)
    assert settings._valid(settings.DEFAULT)

  def test_survives_restart(self, state_dir):
    settings.set_enabled(True)
    settings.set_enter_speed(100)
    settings.set_exit_speed(85)
    assert settings.get() == reload() == (True, 100, 85)

  def test_speeds_keep_their_gap(self, state_dir):
    for enter in settings.ENTER_SPEEDS:
      for exit_ in settings.EXIT_SPEEDS:
        settings.set_enter_speed(enter)
        settings.set_exit_speed(exit_)  # the last one set is kept
        assert settings.get()[1:] == (max(enter, exit_ + 5), exit_)
        settings.set_enter_speed(enter)
        assert settings.get()[1:] == (enter, min(exit_, enter - 5))

  def test_invalid_speeds_rejected(self, state_dir):
    for put, speeds in ((settings.set_enter_speed, (55, 82, 125, -80)), (settings.set_exit_speed, (45, 72, 115, 0))):
      for speed in speeds:
        with self.assertRaises(ValueError):
          put(speed)
    assert settings.get() == settings.DEFAULT

  def test_bad_file_is_off(self, state_dir):
    os.makedirs(state_dir)
    good = {"enabled": True, "enter_speed": 100, "exit_speed": 90}
    contents = [b"", b"1", b"[]", b"{", b"\xff\xfe"]
    contents += [json.dumps(good | bad).encode() for bad in ({"enabled": 1}, {"enter_speed": 90}, {"enter_speed": "100"}, {"exit_speed": 40},
                                                             {"exit_speed": 90.0}, {"enter_speed": None}, {"other": 1})]
    for content in contents:
      with open(os.path.join(state_dir, settings.KEY), "wb") as f:
        f.write(content)
      assert reload() == settings.DEFAULT, content
    with open(os.path.join(state_dir, settings.KEY), "w") as f:
      json.dump(good, f)
    assert reload() == (True, 100, 90)

  def test_failed_save_keeps_choice(self, state_dir):
    with open(state_dir, "w"):  # a file where the directory should be
      pass
    settings.set_enabled(True)
    assert settings.get().enabled

  def test_change_from_another_process(self, state_dir):
    settings.set_enter_speed(90)
    code = ("import sys; from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings as s; " +
            "s.STATE_DIR = sys.argv[1]; s.set_enabled(True)")
    subprocess.run([sys.executable, "-c", code, state_dir], check=True)
    assert settings.get() == (True, 90, 70)


class TestSunnylink(OpenpilotTestCase):
  def read(self, key, param_type):
    param, = json.loads(sunnylinkd.getParams([key])["params"])
    assert param["type"] == param_type.value
    return int(base64.b64decode(param["value"]))

  def save(self, **values: bytes):
    sunnylinkd.saveParams({key: base64.b64encode(value).decode() for key, value in values.items()})

  def test_round_trip(self, state_dir):
    assert {settings.KEY, settings.ENTER_KEY, settings.EXIT_KEY} <= set(sunnylinkd.getParamsAllKeys())
    self.save(HighwayAcc=b"1", HighwayAccEnterSpeed=b"110", HighwayAccExitSpeed=b"95")
    assert settings.get() == (True, 110, 95)
    assert self.read(settings.KEY, ParamKeyType.BOOL) == 1
    assert self.read(settings.ENTER_KEY, ParamKeyType.INT) == 110
    assert self.read(settings.EXIT_KEY, ParamKeyType.INT) == 95
    self.save(HighwayAcc=b"0")
    assert settings.get() == (False, 110, 95)

  def test_bad_value_ignored(self, state_dir):
    for value in (b"83", b"300", b"fast", b"", b"\xff", b"85.5"):
      self.save(HighwayAccEnterSpeed=value, HighwayAccExitSpeed=value)
      assert settings.get() == settings.DEFAULT

  def test_schema_matches_options(self):
    with open(os.path.join(os.path.dirname(sunnylinkd.__file__), "..", "settings_ui.json")) as f:
      panels = json.load(f)["panels"]
    toggle, = [i for p in panels for s in p.get("sections", []) for i in s.get("items", []) if i["key"] == settings.KEY]
    speeds = {i["key"]: range(i["min"], i["max"] + 1, i["step"]) for i in toggle["sub_items"]}
    assert speeds == {settings.ENTER_KEY: settings.ENTER_SPEEDS, settings.EXIT_KEY: settings.EXIT_SPEEDS}
