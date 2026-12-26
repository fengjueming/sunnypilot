"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Which road camera the driving screen shows. Display only: the driving model always uses both cameras.
"""
import os

from openpilot.common.swaglog import cloudlog

KEY = "OnroadCameraView"

# New Params keys need the params library rebuilt, which prebuilt branches can't do, so the option lives in a plain file.
STATE_DIR = "/data/sunnypilot_extra_params"

AUTO = "auto"  # wide at low speed, standard above, only with openpilot longitudinal
STANDARD = "standard"
WIDE = "wide"
OPTIONS = [AUTO, STANDARD, WIDE]

# The driving screen asks every frame and only the UI process writes the option, so read the file once
_current: str | None = None


def _path() -> str:
  return os.path.join(STATE_DIR, KEY)


def get() -> str:
  global _current
  if _current is None:
    try:
      with open(_path()) as f:
        value = f.read().strip()
    except (OSError, UnicodeDecodeError):
      value = AUTO
    _current = value if value in OPTIONS else AUTO
  return _current


def put(view: str) -> None:
  global _current
  assert view in OPTIONS
  _current = view
  try:
    os.makedirs(STATE_DIR, exist_ok=True)
    tmp = _path() + ".tmp"
    with open(tmp, "w") as f:
      f.write(view)
      f.flush()
      os.fsync(f.fileno())
    os.replace(tmp, _path())
  except OSError:
    cloudlog.exception("failed to save the camera view")
