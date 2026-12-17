"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Settings stored outside Params, served to sunnylink as BOOL params.

New Params keys need the params library rebuilt, which prebuilt branches can't do, so these options live in plain files.
sunnylinkd lists, reads and saves them under their key like any other param.
"""
from collections.abc import Callable

from openpilot.common.params import ParamKeyType
from openpilot.sunnypilot.selfdrive.car import toyota_follow_distance

# key -> (getter, setter)
VIRTUAL_BOOL_PARAMS: dict[str, tuple[Callable[[], bool], Callable[[bool], None]]] = {
  toyota_follow_distance.KEY: (toyota_follow_distance.is_enabled, toyota_follow_distance.set_enabled),
}

TYPE = ParamKeyType.BOOL


def is_virtual(key: str) -> bool:
  return key in VIRTUAL_BOOL_PARAMS


def get_bytes(key: str) -> bytes:
  getter, _ = VIRTUAL_BOOL_PARAMS[key]
  return b"1" if getter() else b"0"


def put_bytes(key: str, value: bytes) -> None:
  _, setter = VIRTUAL_BOOL_PARAMS[key]
  setter(value.decode("utf-8").strip().lower() in ("true", "1", "yes"))
