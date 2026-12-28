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

# The driving screen asks every frame and sunnylinkd can change the option too, so only read the file when it changes
_current = AUTO
_stamp: tuple[int, int] | None = None


def _path() -> str:
  return os.path.join(STATE_DIR, KEY)


def _stamp_of(st: os.stat_result) -> tuple[int, int]:
  return st.st_ino, st.st_mtime_ns


def _file_stamp() -> tuple[int, int] | None:
  try:
    return _stamp_of(os.stat(_path()))
  except OSError:
    return None


def get() -> str:
  global _current, _stamp
  stamp = _file_stamp()
  if stamp != _stamp:
    _stamp = stamp
    try:
      with open(_path()) as f:
        value = f.read().strip()
    except (OSError, UnicodeDecodeError):
      value = AUTO
    _current = value if value in OPTIONS else AUTO
  return _current


def put(view: str) -> None:
  global _current, _stamp
  assert view in OPTIONS
  _current = view
  try:
    os.makedirs(STATE_DIR, exist_ok=True)
    tmp = f"{_path()}.{os.getpid()}.tmp"  # the UI and sunnylinkd can both write
    with open(tmp, "w") as f:
      f.write(view)
      f.flush()
      os.fsync(f.fileno())
      stamp = _stamp_of(os.fstat(f.fileno()))
    os.replace(tmp, _path())
    _stamp = stamp
  except OSError:
    cloudlog.exception("failed to save the camera view")
    _stamp = _file_stamp()  # keep the choice until the file changes


def get_index() -> int:
  return OPTIONS.index(get())


def put_index(index: int) -> None:
  if not 0 <= index < len(OPTIONS):
    raise ValueError(f"invalid camera view {index}")
  put(OPTIONS[index])
