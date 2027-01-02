"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

The highway ACC options: on or off, and the speeds to leave the driving model out and bring it back.

New Params keys need the params library rebuilt, which prebuilt branches can't do, so they live in a plain file.
The three share one file, so the planner never sees only half of a change.
"""
import json
import os
import threading
from typing import NamedTuple

from openpilot.common.swaglog import cloudlog

KEY = "HighwayAcc"
ENTER_KEY = "HighwayAccEnterSpeed"
EXIT_KEY = "HighwayAccExitSpeed"
STATE_DIR = "/data/sunnypilot_extra_params"

# km/h
SPEED_STEP = 5
MIN_GAP = 5  # the exit speed stays at least this far below the enter speed
ENTER_SPEEDS = range(60, 120 + 1, SPEED_STEP)
EXIT_SPEEDS = range(50, 110 + 1, SPEED_STEP)


class Settings(NamedTuple):
  enabled: bool = False
  enter_speed: int = 80
  exit_speed: int = 70


DEFAULT = Settings()

# The UI, sunnylinkd and plannerd each keep a copy, and only read the file again when it changes
_current = DEFAULT
_stamp: tuple[int, int] | None = None
_write_lock = threading.Lock()  # sunnylinkd saves from several threads


def _path() -> str:
  return os.path.join(STATE_DIR, KEY)


def _stamp_of(st: os.stat_result) -> tuple[int, int]:
  return st.st_ino, st.st_mtime_ns


def _file_stamp() -> tuple[int, int] | None:
  try:
    return _stamp_of(os.stat(_path()))
  except OSError:
    return None


def _valid(s: Settings) -> bool:
  return type(s.enabled) is bool and type(s.enter_speed) is int and type(s.exit_speed) is int and \
         s.enter_speed in ENTER_SPEEDS and s.exit_speed in EXIT_SPEEDS and s.exit_speed <= s.enter_speed - MIN_GAP


def _read() -> Settings:
  try:
    with open(_path()) as f:
      settings = Settings(**json.load(f))
  except (OSError, ValueError, TypeError):
    return DEFAULT
  return settings if _valid(settings) else DEFAULT


def get() -> Settings:
  global _current, _stamp
  stamp = _file_stamp()
  if stamp != _stamp:
    _stamp = stamp
    _current = _read()
  return _current


def _put(settings: Settings) -> None:
  global _current, _stamp
  assert _valid(settings)
  _current = settings
  try:
    os.makedirs(STATE_DIR, exist_ok=True)
    tmp = f"{_path()}.{os.getpid()}.tmp"  # the UI and sunnylinkd can both write
    with open(tmp, "w") as f:
      json.dump(settings._asdict(), f)
      f.flush()
      os.fsync(f.fileno())
      stamp = _stamp_of(os.fstat(f.fileno()))
    os.replace(tmp, _path())
    _stamp = stamp
  except OSError:
    cloudlog.exception("failed to save the highway ACC settings")
    _stamp = _file_stamp()  # keep the choice until the file changes


def set_enabled(enabled: bool) -> None:
  with _write_lock:
    _put(get()._replace(enabled=enabled))


def set_enter_speed(speed: int) -> None:
  """Moves the exit speed down too if it would be too close."""
  if speed not in ENTER_SPEEDS:
    raise ValueError(f"invalid highway ACC enter speed {speed}")
  with _write_lock:
    settings = get()
    _put(settings._replace(enter_speed=speed, exit_speed=min(settings.exit_speed, speed - MIN_GAP)))


def set_exit_speed(speed: int) -> None:
  """Moves the enter speed up too if it would be too close."""
  if speed not in EXIT_SPEEDS:
    raise ValueError(f"invalid highway ACC exit speed {speed}")
  with _write_lock:
    settings = get()
    _put(settings._replace(exit_speed=speed, enter_speed=max(settings.enter_speed, speed + MIN_GAP)))
