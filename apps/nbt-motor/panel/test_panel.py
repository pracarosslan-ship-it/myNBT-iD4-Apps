# SPDX-License-Identifier: GPL-3.0-only
# verify the built NBT Motor page in both layouts; --preview renews its picture in docs/images
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path[:0] = [str(ROOT / "platform/diesel/panel"), str(ROOT / "platform/sport-page/panel"), str(ROOT / "tools/build")]
from verify import verify

SHOWN = ([55000, 55001, 55071, 55018, 55011, 55034, 55031, 55017, 55011, 55011, 55016, 55057],
         ["780 rpm", "0.04 bar", "57 \xb0C", "55 \xb0C", "291 bar", "0.8 L/h", "2 mbar", "9 L", "94 %"])

if __name__ == "__main__":
    verify("nbt-motor", "NbtMotor", [55000, 55001, *range(55010, 55061), *range(55070, 55074)], 9, {"nbt-motor": SHOWN})
