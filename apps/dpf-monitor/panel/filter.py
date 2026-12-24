# SPDX-License-Identifier: GPL-3.0-only
# the particulate filter in its steel can, cut open, with the soot in its cells
from PIL import Image, ImageDraw

from tiles import FINE, scaled, smooth

SIZE = 420, 170
WINDOW = 112, 38, 308, 132
STEPS = 20


# a round part seen from the side: bright along its middle, dark at both edges
def steel(draw, points, low, high):
    for y in range(low*FINE, high*FINE):
        at = (y/FINE-low) / (high-low)
        shade = round(70 + 165*max(0, 1-abs(at-.32)*1.75))
        edges = []
        for (x1, y1), (x2, y2) in zip(points, points[1:]+points[:1]):
            y1, y2 = y1*FINE, y2*FINE
            if min(y1, y2) <= y < max(y1, y2):
                edges.append((x1 + (x2-x1)*(y-y1)/(y2-y1))*FINE)
        if len(edges) >= 2:
            draw.line((min(edges), y, max(edges), y), (shade, shade, min(255, shade+6)))


def body():
    def paint(draw):
        steel(draw, [(0, 68), (48, 68), (48, 102), (0, 102)], 68, 102)
        steel(draw, [(372, 68), (420, 68), (420, 102), (372, 102)], 68, 102)
        steel(draw, [(42, 64), (92, 18), (92, 152), (42, 106)], 18, 152)
        steel(draw, [(328, 18), (378, 64), (378, 106), (328, 152)], 18, 152)
        steel(draw, [(88, 14), (332, 14), (332, 156), (88, 156)], 14, 156)
        for x in (88, 324):
            steel(draw, [(x, 6), (x+9, 6), (x+9, 164), (x, 164)], 6, 164)
        draw.rounded_rectangle(scaled(*WINDOW), 12*FINE, "#2a1f1c", "#15171b", 3*FINE)
        cells(draw, "#6d564e")
    return smooth(SIZE, paint)


def cells(draw, color, end=WINDOW[2]):
    for x in range(WINDOW[0]+6, WINDOW[2]-9, 9):
        for y in range(WINDOW[1]+6, WINDOW[3]-9, 9):
            if x+6 <= end:
                draw.rectangle(scaled(x, y, x+6, y+6), color)


def loads():
    left, top, right, bottom = WINDOW
    for step in range(STEPS+1):
        end = left+4 + (right-left-8)*step/STEPS

        def paint(draw):
            if step:
                draw.rectangle(scaled(left+4, top+5, end, bottom-5), "#1b6f9e")
                cells(draw, "#46b4e6", end)
        yield smooth(SIZE, paint)
    yield Image.new("RGBA", SIZE)


def icon(image, name, x, y):
    def paint(draw):
        line = {"fill": "white", "width": 3*FINE}
        if name == "soot":
            for cx, cy in ((17, 6), (9, 17), (25, 17), (4, 28), (17, 28), (30, 28)):
                draw.ellipse(scaled(cx-4, cy-4, cx+4, cy+4), "white")
        elif name == "ash":
            draw.line(scaled(17, 4, 32, 30, 2, 30, 17, 4, 32, 30), joint="curve", **line)
            draw.ellipse(scaled(14, 19, 20, 25), "white")
        elif name == "road":
            draw.line(scaled(10, 3, 3, 31), **line)
            draw.line(scaled(24, 3, 31, 31), **line)
            for top in (3, 14, 25):
                draw.line(scaled(17, top, 17, top+6), **line)
        elif name == "heat":
            draw.rounded_rectangle(scaled(10, 2, 18, 24), 4*FINE, outline="white", width=3*FINE)
            draw.ellipse(scaled(7, 19, 21, 33), "white")
            for top in (6, 12, 18):
                draw.line(scaled(23, top, 31, top), **line)
        elif name in ("gauge", "clock"):
            draw.ellipse(scaled(2, 2, 32, 32), outline="white", width=3*FINE)
            draw.line(scaled(17, 17, *((25, 9) if name == "gauge" else (17, 8))), **line)
            if name == "clock":
                draw.line(scaled(17, 17, 24, 21), **line)
        elif name == "cycle":
            for start in (200, 20):
                draw.arc(scaled(4, 4, 30, 30), start, start+130, **line)
            draw.polygon(scaled(24, 14, 34, 14, 29, 22), "white")
            draw.polygon(scaled(0, 20, 10, 20, 5, 12), "white")
        elif name == "fuel":
            draw.polygon(scaled(17, 2, 27, 18, 7, 18), "white")
            draw.ellipse(scaled(6, 11, 28, 33), "white")
    image.alpha_composite(smooth((36, 36), paint), (x, y))
