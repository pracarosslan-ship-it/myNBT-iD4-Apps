# SPDX-License-Identifier: GPL-3.0-only
# verify the built DPF Monitor page in both layouts; --preview renews its picture in docs/images
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path[:0] = [str(ROOT / "platform/diesel/panel"), str(ROOT / "platform/sport-page/panel"), str(ROOT / "tools/build")]
from verify import verify

NOW = ([55000, 55002, 55015, 55041],
       ["12.2 g", "20.0 g", "21 km", "123 \xb0C", "6 mbar", "345 km", "27 %", "", "", ""])
PAST = ([55001, 55003, 55031, 55041],
        ["412", "7.0 h", "1.5 l", "1.5 h", "345 km", "184321 km", "", "331 km", "378 km", "-"])

if __name__ == "__main__":
    verify("dpf-monitor", "DpfMonitor", [*range(55000, 55004), *range(55010, 55032), *range(55040, 55044)], 10,
           {"dpf-monitor": NOW, "statistics": PAST}, 2)
