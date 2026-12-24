# SPDX-License-Identifier: GPL-3.0-only
# build the NBT Motor page and this app's copy of the QNX reader
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "tools/build"))
from diesel_app import build

if __name__ == "__main__":
    build(HERE, "NbtMotor", ("NBT Motor", "NBT Motor"))
