"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import tempfile
from types import SimpleNamespace

from openpilot.cereal.visionipc import VisionStreamType
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.mici.onroad.augmented_road_view import AugmentedRoadView as MiciRoadView
from openpilot.selfdrive.ui.onroad.augmented_road_view import AugmentedRoadView as TiciRoadView
from openpilot.sunnypilot.selfdrive.ui import camera_view

NARROW = VisionStreamType.VISION_STREAM_NARROW_ROAD
WIDE = VisionStreamType.VISION_STREAM_WIDE_ROAD


def state_dir(monkeypatch):
  with tempfile.TemporaryDirectory() as d:
    monkeypatch.setattr(camera_view, "STATE_DIR", os.path.join(d, "params"))
    monkeypatch.setattr(camera_view, "_current", None)
    yield camera_view.STATE_DIR


def reload():
  camera_view._current = None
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
