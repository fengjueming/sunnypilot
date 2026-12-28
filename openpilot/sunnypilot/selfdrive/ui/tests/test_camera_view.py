"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import base64
import json
import os
import subprocess
import sys
import tempfile
from types import SimpleNamespace

from openpilot.cereal.visionipc import VisionStreamType
from openpilot.common.params import ParamKeyType
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.mici.onroad.augmented_road_view import AugmentedRoadView as MiciRoadView
from openpilot.selfdrive.ui.onroad.augmented_road_view import AugmentedRoadView as TiciRoadView
from openpilot.sunnypilot.selfdrive.ui import camera_view
from openpilot.sunnypilot.sunnylink.athena import sunnylinkd

NARROW = VisionStreamType.VISION_STREAM_NARROW_ROAD
WIDE = VisionStreamType.VISION_STREAM_WIDE_ROAD


def state_dir(monkeypatch):
  with tempfile.TemporaryDirectory() as d:
    monkeypatch.setattr(camera_view, "STATE_DIR", os.path.join(d, "params"))
    monkeypatch.setattr(camera_view, "_current", camera_view.AUTO)
    monkeypatch.setattr(camera_view, "_stamp", None)
    yield camera_view.STATE_DIR


def reload():
  camera_view._current, camera_view._stamp = camera_view.AUTO, None
  return camera_view.get()


def shown_stream(road_view, v_ego, current=NARROW, long=True, available=(NARROW, WIDE)):
  view = SimpleNamespace(stream_type=current, available_streams=set(available))
  view.switch_stream = lambda stream: setattr(view, "stream_type", stream)
  sm = {"carParams": SimpleNamespace(openpilotLongitudinalControl=long), "carState": SimpleNamespace(vEgo=v_ego)}
  road_view._switch_stream_if_needed(view, sm)
  return view.stream_type


class TestCameraView(OpenpilotTestCase):
  def test_defaults_to_auto(self, state_dir):
    assert camera_view.get() == camera_view.AUTO

  def test_choice_survives_restart(self, state_dir):
    for view in camera_view.OPTIONS:
      camera_view.put(view)
      assert camera_view.get() == view
      assert reload() == view

  def test_bad_file_is_auto(self, state_dir):
    os.makedirs(state_dir)
    for content in (b"", b"driver", b"\xff\xfe"):
      with open(os.path.join(state_dir, camera_view.KEY), "wb") as f:
        f.write(content)
      assert reload() == camera_view.AUTO

  def test_failed_save_keeps_choice(self, state_dir):
    with open(state_dir, "w"):  # a file where the directory should be
      pass
    camera_view.put(camera_view.WIDE)
    assert camera_view.get() == camera_view.WIDE

  def test_auto(self, state_dir):
    for road_view in (MiciRoadView, TiciRoadView):
      assert shown_stream(road_view, 0.) == WIDE
      assert shown_stream(road_view, 30., WIDE) == NARROW
      assert shown_stream(road_view, 7., WIDE) == WIDE
      assert shown_stream(road_view, 7., NARROW) == NARROW
      assert shown_stream(road_view, 0., WIDE, long=False) == NARROW

  def test_fixed(self, state_dir):
    for road_view in (MiciRoadView, TiciRoadView):
      for view, stream in ((camera_view.STANDARD, NARROW), (camera_view.WIDE, WIDE)):
        camera_view.put(view)
        for v_ego in (0., 7., 30.):
          for current in (NARROW, WIDE):
            for long in (True, False):
              assert shown_stream(road_view, v_ego, current, long) == stream

  def test_wide_unavailable(self, state_dir):
    camera_view.put(camera_view.WIDE)
    for road_view in (MiciRoadView, TiciRoadView):
      assert shown_stream(road_view, 0., available=(NARROW,)) == NARROW


class TestSunnylink(OpenpilotTestCase):
  def read(self):
    param, = json.loads(sunnylinkd.getParams([camera_view.KEY])["params"])
    assert param["type"] == ParamKeyType.INT.value
    return int(base64.b64decode(param["value"]))

  def save(self, value: bytes):
    sunnylinkd.saveParams({camera_view.KEY: base64.b64encode(value).decode()})

  def test_round_trip(self, state_dir):
    assert camera_view.KEY in sunnylinkd.getParamsAllKeys()
    assert self.read() == 0
    for i, view in enumerate(camera_view.OPTIONS):
      self.save(str(i).encode())
      assert camera_view.get() == view
      assert self.read() == i

  def test_bad_value_ignored(self, state_dir):
    camera_view.put(camera_view.WIDE)
    for value in (b"3", b"-1", b"wide", b"", b"\xff"):
      self.save(value)
      assert camera_view.get() == camera_view.WIDE

  def test_change_from_another_process(self, state_dir):
    camera_view.put(camera_view.STANDARD)
    code = ("import sys; from openpilot.sunnypilot.selfdrive.ui import camera_view; " +
            "camera_view.STATE_DIR = sys.argv[1]; camera_view.put(camera_view.WIDE)")
    subprocess.run([sys.executable, "-c", code, state_dir], check=True)
    assert camera_view.get() == camera_view.WIDE

  def test_schema_matches_options(self):
    with open(os.path.join(os.path.dirname(sunnylinkd.__file__), "..", "settings_ui.json")) as f:
      panels = json.load(f)["panels"]
    item, = [i for p in panels for s in p.get("sections", []) for i in s.get("items", []) if i["key"] == camera_view.KEY]
    assert [(o["value"], o["label"].lower()) for o in item["options"]] == list(enumerate(camera_view.OPTIONS))
