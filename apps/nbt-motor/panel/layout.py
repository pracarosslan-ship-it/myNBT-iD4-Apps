# SPDX-License-Identifier: GPL-3.0-only
# NBT Motor: nine tiles in three columns; the split screen keeps the first two
from pathlib import Path

from PIL import Image

from classic_page import ClassicPage
import split_screen
from tiles import PILL, bars, pills, tile

NAMES = ("ENGINE SPEED", "BOOST", "COOLANT", "ENGINE OIL", "RAIL PRESSURE", "INSTANT CONSUMPTION", "DPF \u0394P",
         "FUEL IN TANK", "BATTERY CHARGE")
STEPS = 50
WIDTH, HEIGHT, TOP = 332, 104, 40
SPLIT = split_screen.WIDTH


def spots():
    for i in range(9):
        yield 346*(i % 3), TOP+111*(i//3)


class Panel(ClassicPage):
    def __init__(self):
        super().__init__(Path(__file__).resolve().parents[1] / "page/template.xml")

    def generate(self, target):
        page = Image.new("RGBA", (1024, 374))
        for name, (x, y) in zip(NAMES, spots()):
            tile(page, name, x, y, WIDTH, HEIGHT)
        self.add(55000, [page, page.crop((0, 0, SPLIT, 374))])
        self.add(55010, bars(WIDTH-32, STEPS))
        self.add(55070, pills())
        self.place(31, 55000, 0, 0)
        self.split = True
        self.place(32, 55001, 0, 0)
        self.place(33, 55070, SPLIT-PILL[0]-10, 2)
        self.split = False
        self.place(33, 55070, 1024-PILL[0], 2)
        for i, (x, y) in enumerate(spots()):
            self.place(34+i, 55010, x+16, y+84)
            at = x+16, y+56
            beside = i % 3 < 2
            if beside:
                self.move([34+i], 0, 0)
            self.word(43+i, at, at if beside else None, width=220)
        return self.save(target)
