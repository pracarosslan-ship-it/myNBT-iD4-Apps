# SPDX-License-Identifier: GPL-3.0-only
# verify the package of a page of platform/diesel in both layouts and draw what it shows
from pathlib import Path
import sys

from PIL import Image, ImageDraw, ImageFont

from classic_check import check, preview, size, spot
import split_screen

ROOT = Path(__file__).resolve().parents[3]


# the buttons are iDrive's own: take them off the page before the images and words are checked
def without_buttons(page, count):
    items = page.find("components")
    buttons = items.findall("button")
    assert len(buttons) == count
    for button in buttons:
        items.remove(button)
        (x, y), (width, height) = spot(button, False), size(button)
        assert x >= 0 and x + width <= split_screen.WIDTH and y + height <= 390, (button.attrib, x, y)
    return buttons


def draw_buttons(image, buttons):
    draw = ImageDraw.Draw(image)
    font = ImageFont.truetype(str(ROOT / "platform/sport-page/panel/fonts/SairaCondensed-Medium.ttf"), 34)
    for button in buttons:
        (x, y), (width, height) = spot(button, False), size(button)
        draw.rounded_rectangle((x, y, x + width, y + height), 6, (40, 44, 50), (120, 125, 132))
        draw.text((x + width // 2, y + height // 2), button.get("text"), (252, 252, 252), font, "mm")


def verify(app, name, images, words, shown, buttons=0):
    """shown: file name -> (ids, texts) as the page's host test prints them"""
    # classic_check reads the page itself, so hand it a copy of the tree without the buttons
    import classic_check
    payload, found = ROOT / "build" / app / "page/payload", []
    parse = classic_check.ET.parse

    def parsed(path):
        tree = parse(path)
        found.extend(without_buttons(tree.find(".//hmiState[@id='10']"), buttons))
        return tree
    classic_check.ET.parse = parsed
    try:
        page, models, pictures = check(payload, name, images, words)
    finally:
        classic_check.ET.parse = parse
    for target, (ids, texts) in shown.items():
        assert set(ids) <= set(pictures) and len(texts) == words
        for split in (False, True):
            image = preview(page, models, pictures, ids, texts, split)
            draw_buttons(image, found)
            image.convert("RGB").save(ROOT / "build" / app / f"{target}{'-split' if split else ''}.png")
            if "--preview" in sys.argv and target == app and not split:
                image.convert("RGB").save(ROOT / f"docs/images/{app}.png")
    print(f"{name}: both layouts, {len(pictures)} images, {words} texts and {len(found)} buttons verified")
