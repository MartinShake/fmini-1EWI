#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# fmini-1EWI: the power-on picture for the wind synth version: assets/fmini-splash.png with a wind controller (drawn here)
# in the place of the line under the logo -> assets/fmini-splash-wind.png.   python3 tools/gen_wind_splash.py
import pathlib
from PIL import Image, ImageDraw, ImageFilter
root = pathlib.Path(__file__).resolve().parent.parent
im = Image.open(root / "assets" / "fmini-splash.png").convert("RGB").resize((960, 960), Image.LANCZOS)
S = 4                                                   # drawn at 4 x 4 the screen's pixels, 4 times finer still
L = Image.new("RGBA", (960 * S, 200 * S), (0, 0, 0, 0))
d = ImageDraw.Draw(L)
def R(x0, y0, x1, y1, r, f, o=None, w=0): d.rounded_rectangle([v * S for v in (x0, y0, x1, y1)], r * S, fill=f, outline=o, width=w * S)
def P(p, f): d.polygon([(x * S, y * S) for x, y in p], fill=f)
def C(x, y, r, f):
    d.ellipse([(x - r - 2) * S, (y - r - 2) * S, (x + r + 2) * S, (y + r + 2) * S], fill=(20, 20, 22))
    d.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], fill=f)
    d.ellipse([(x - r * .6) * S, (y - r * .75) * S, (x + r * .3) * S, (y + r * .05) * S], fill=tuple(min(255, v + 34) for v in f))
SIL = (186, 190, 196)
y = 100
P([(60, y - 7), (96, y - 15), (142, y - 17), (142, y + 17), (96, y + 15), (60, y + 9)], (236, 234, 226))     # mouthpiece
P([(64, y - 5), (98, y - 12), (138, y - 13), (138, y - 6), (98, y - 5)], (255, 255, 252))
R(138, y - 22, 166, y + 22, 5, (120, 124, 130))                                                              # collar
R(160, y - 32, 900, y + 32, 14, (150, 154, 162))                                                             # body: a light rim, then dark
R(164, y - 28, 896, y + 28, 11, (46, 48, 54))
R(168, y - 26, 892, y - 14, 6, (92, 96, 104))                                                                # .. its shine
for x in (232, 284, 336): C(x, y + 5, 15, SIL)                                                               # left hand
R(374, y - 8, 392, y + 18, 5, SIL)
R(400, y - 8, 418, y + 18, 5, SIL)
for x in (520, 572, 624, 676): C(x, y + 5, 15, SIL)                                                          # right hand
R(712, y - 8, 730, y + 18, 5, SIL)
R(738, y - 8, 756, y + 18, 5, SIL)
R(446, y - 6, 490, y + 16, 4, (255, 106, 0))                                                                 # a mark of the logo's orange
d.line([(v * S) for v in (820, y - 26, 820, y + 26)], fill=(110, 114, 122), width=3 * S)
R(896, y - 9, 912, y + 9, 3, (150, 154, 162))                                                                # USB
L = L.resize((960, 200), Image.LANCZOS)
ImageDraw.Draw(im).rectangle([0, 256, 960, 374], fill=(0, 0, 0))                                             # the line under the logo
im.paste(L, (0, 318 - 100), L)
im.save(root / "assets" / "fmini-splash-wind.png")
print("wrote assets/fmini-splash-wind.png")
