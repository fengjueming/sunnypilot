"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Settings stored outside Params, served to sunnylink like any other param.

New Params keys need the params library rebuilt, which prebuilt branches can't do, so these options live in plain files.
sunnylinkd lists, reads and saves them under their key with the type given here.
"""
from collections.abc import Callable
from typing import NamedTuple

from openpilot.common.params import ParamKeyType
from openpilot.sunnypilot.selfdrive.car import toyota_follow_distance
from openpilot.sunnypilot.selfdrive.controls.lib import highway_acc_settings
from openpilot.sunnypilot.selfdrive.ui import camera_view


class VirtualParam(NamedTuple):
  type: ParamKeyType  # BOOL or INT
  get: Callable[[], int]
  put: Callable[[int], None]


VIRTUAL_PARAMS: dict[str, VirtualParam] = {
  toyota_follow_distance.KEY: VirtualParam(ParamKeyType.BOOL, toyota_follow_distance.is_enabled,
                                           lambda value: toyota_follow_distance.set_enabled(bool(value))),
  camera_view.KEY: VirtualParam(ParamKeyType.INT, camera_view.get_index, camera_view.put_index),
  highway_acc_settings.KEY: VirtualParam(ParamKeyType.BOOL, lambda: highway_acc_settings.get().enabled,
                                         lambda value: highway_acc_settings.set_enabled(bool(value))),
  highway_acc_settings.ENTER_KEY: VirtualParam(ParamKeyType.INT, lambda: highway_acc_settings.get().enter_speed,
                                               highway_acc_settings.set_enter_speed),
  highway_acc_settings.EXIT_KEY: VirtualParam(ParamKeyType.INT, lambda: highway_acc_settings.get().exit_speed,
                                              highway_acc_settings.set_exit_speed),
}


def is_virtual(key: str) -> bool:
  return key in VIRTUAL_PARAMS


def get_type(key: str) -> ParamKeyType:
  return VIRTUAL_PARAMS[key].type


def get_bytes(key: str) -> bytes:
  return str(int(VIRTUAL_PARAMS[key].get())).encode("utf-8")


def put_bytes(key: str, value: bytes) -> None:
  """Raises ValueError if the value doesn't fit the option."""
  param = VIRTUAL_PARAMS[key]
  text = value.decode("utf-8").strip().lower()
  param.put(text in ("true", "1", "yes") if param.type == ParamKeyType.BOOL else int(text))
