# SPDX-License-Identifier: GPL-3.0-only
# the framed tiles, bars and the regeneration state that the diesel pages share
from PIL import Image, ImageDraw

from draw import GRAY, RED, WHITE, font

FINE = 4
EDGE, FILL, OFF = "#4a515b", (10, 13, 18, 150), "#30353d"
STATES = (("Regeneration: no data", "#69717c"), ("Regeneration not running", RED),
          ("Regeneration requested", "#f0a020"), ("Regeneration running", "#35c46a"))
PILL = 320, 32


def smooth(size, paint):
    image = Image.new("RGBA", (size[0]*FINE, size[1]*FINE))
    paint(ImageDraw.Draw(image))
    return image.resize(size, Image.Resampling.LANCZOS)


def scaled(*values):
    return [round(value*FINE) for value in values]


def text(image, words, x, baseline, size, color=GRAY, anchor="ls", weight="Medium"):
    ImageDraw.Draw(image).text((x, baseline), words, color, font=font(size, weight), anchor=anchor)


def tile(image, caption, x, y, width, height, inset=16, stripes=True):
    def paint(draw):
        draw.rounded_rectangle(scaled(1, 1, width-2, height-2), 10*FINE, FILL, EDGE, 2*FINE)
        for i in range(3 if stripes else 0):
            left = width-52+13*i
            draw.polygon(scaled(left+14, 5, left+21, 5, left+7, 27, left, 27), RED)
    image.alpha_composite(smooth((width, height), paint), (x, y))
    text(image, caption, x+inset, y+27, 21, WHITE, weight="Bold")


# the bar at each level: red up to the reading, whose end is white
def bars(width, steps, height=10):
    for level in range(steps+1):
        def paint(draw):
            end = 4+(width-8)*level/steps
            draw.rounded_rectangle(scaled(0, 2, width-1, height-3), 2*FINE, OFF)
            if level:
                draw.rounded_rectangle(scaled(0, 2, end, height-3), 2*FINE, RED)
            draw.rectangle(scaled(end-2, 0, end+2, height-1), WHITE)
        yield smooth((width, height), paint)


def pills():
    for words, color in STATES:
        image = smooth(PILL, lambda draw: (draw.rounded_rectangle(scaled(1, 1, 318, 30), 8*FINE, FILL, EDGE, 2*FINE),
                                           draw.ellipse(scaled(12, 9, 26, 23), color)))
        text(image, words, 38, 24, 23, WHITE)
        yield image
