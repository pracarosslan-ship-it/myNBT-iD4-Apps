# SPDX-License-Identifier: GPL-3.0-only
# DPF Monitor: three tiles on each side of the filter, and the two buttons below
from pathlib import Path

from PIL import Image

from classic_page import MIDDLE, RIGHT, ClassicPage, element
from draw import WHITE
from filter import SIZE, body, icon, loads
import split_screen
from tiles import PILL, pills, text, tile

NOW = (("soot", "SOOT"), ("ash", "ASH"), ("road", "SINCE REGENERATION"),
       ("heat", "TEMPERATURE BEFORE DPF"), ("gauge", "PRESSURE DIFFERENCE"), ("cycle", "REGENERATION EVERY"))
PAST = (("cycle", "REGENERATIONS"), ("clock", "TIME REGENERATING"), ("fuel", "FUEL SINCE REGENERATION"),
        ("clock", "TIME SINCE REGENERATION"), ("road", "AVERAGE DISTANCE"), ("road", "LAST REGENERATION AT"))
SPLIT, WIDTH, HEIGHT, PITCH = split_screen.WIDTH, 260, 98, 104
RIGHT_SIDE = 700, 1022-700
CAN = (SPLIT+WIDTH-SIZE[0])//2, 40
MIDDLE_X = CAN[0]+SIZE[0]//2
HISTORY = 100, 48
# button texts after the menu entry and title: action, model, left end
TEXTS = ("Monitor", "Statistics")
BUTTONS = ((40, 60, 200), (41, 61, 440))


def spots():
    for i in range(6):
        yield ((0, PITCH*i, WIDTH) if i < 3 else (RIGHT_SIDE[0], PITCH*(i-3), RIGHT_SIDE[1]))


def backdrop(entries, past):
    image = Image.new("RGBA", (1024, 374))
    for (name, caption), (x, y, width) in zip(entries, spots()):
        tile(image, caption, x, y, width, HEIGHT, stripes=False)
        icon(image, name, x+16, y+44)
    if past:
        text(image, "DISTANCE BETWEEN REGENERATIONS", MIDDLE_X, 52, 23, WHITE, "ms", "Bold")
        for i, words in enumerate(("Last", "Before", "Before that")):
            text(image, words, CAN[0]+50, HISTORY[0]+8+HISTORY[1]*i, 26)
    else:
        image.alpha_composite(body(), CAN)
    return image


class Panel(ClassicPage):
    def __init__(self):
        super().__init__(Path(__file__).resolve().parents[1] / "page/template.xml")

    def generate(self, target):
        pages = [backdrop(NOW, False), backdrop(PAST, True)]
        self.add(55000, pages)
        self.add(55002, [page.crop((0, 0, SPLIT, 374)) for page in pages])
        self.add(55010, loads())
        self.add(55040, pills())
        self.place(31, 55000, 0, 0)
        self.split = True
        self.place(32, 55002, 0, 0)
        self.split = False
        self.place(33, 55010, *CAN)
        self.place(34, 55040, MIDDLE_X-PILL[0]//2, 262)
        self.move((33, 34), 0, 0)
        for i, (x, y, _) in enumerate(spots()):
            at = x+66, y+62
            self.word(35+i, at, at if i < 3 else None, width=180)
        middle = MIDDLE_X, CAN[1]+SIZE[1]//2
        self.word(41, middle, middle, MIDDLE, 120)
        for i in range(3):
            at = CAN[0]+SIZE[0]-50, HISTORY[0]+HISTORY[1]*i
            self.word(42+i, at, at, RIGHT, 180)
        return self.save(target)

    def widgets(self):
        super().widgets()
        models, actions = self.tree.find(".//models"), self.tree.find(".//actions")
        for i, (action, model, left) in enumerate(BUTTONS):
            element(actions, "raAction", id=action)
            element(models, "textIdModel", id=model, textId=3+i, preinst="false")
            button = element(self.items, "button", id=100+model, action=action, model=model, text=TEXTS[i])
            props = element(button, "properties")
            for key, value in ((1, "true"), (2, "true"), (3, "true"), (9, 230), (10, 50), (20, left+4), (21, 328)):
                element(props, "property", id=key, value=value)
