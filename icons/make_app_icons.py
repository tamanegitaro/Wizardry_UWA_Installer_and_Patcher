#!/usr/bin/env python3
"""Generates the program icons of UWA Installer and UWA Patch Manager.

Same style as the launcher icons (launcher/Source/Icons/tools/make_icons.py, whose background
and .ico writer are reused): a colour gradient with a fine grain, and on top, in white with a
soft shadow, "UWA" set in the Pirata One typeface (SIL Open Font License 1.1, unmodified file in
launcher/Source/Icons/tools/fonts/) with a small mark under it:
  installer/src/uwa_installer.ico  steel blue,  "Installer" (Pirata One)
  patch-manager/src/app.ico        deep teal,   a spanner drawn by this script
No third-party image is used. The output is byte-for-byte reproducible.

usage: python3 icons/make_app_icons.py [--preview preview.png]      (from the repository root)
needs: Pillow (with FreeType), numpy
"""
import math, os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, 'launcher', 'Source', 'Icons', 'tools')
sys.path.insert(0, TOOLS)
import make_icons as M          # background(), write_ico(), S
S = M.S
PIRATA = os.path.join(TOOLS, 'fonts', 'PirataOne-Regular.ttf')


def text(t, px, font=PIRATA):
    f = ImageFont.truetype(font, px)
    l, tp, r, b = f.getbbox(t); m = Image.new('L', (r - l + 40, b - tp + 40), 0)
    ImageDraw.Draw(m).text((20 - l, 20 - tp), t, font=f, fill=255); return m.crop(m.getbbox())

def fit_w(m, w): return m.resize((w, max(1, round(m.height * w / m.width))), Image.LANCZOS)
def fit_h(m, h): return m.resize((max(1, round(m.width * h / m.height)), h), Image.LANCZOS)

def place(canvas, m, cx, cy): canvas.paste(255, (int(cx - m.width / 2), int(cy - m.height / 2)), m)

def uwa():
    m = Image.new('L', (S, S), 0); place(m, fit_w(text('UWA', 600), int(S * 0.80)), S / 2, 400); return m

def spanner(cx, cy, L, W):
    k = 4; big = Image.new('L', (S * k, S * k), 0); d = ImageDraw.Draw(big)
    def circ(x, y, r, f): d.ellipse([(cx + x - r) * k, (cy + y - r) * k, (cx + x + r) * k, (cy + y + r) * k], fill=f)
    def poly(pts, f): d.polygon([((cx + x) * k, (cy + y) * k) for x, y in pts], fill=f)
    R = W * 1.35; hx = L / 2 - R; rx = -L / 2 + R * 0.9
    poly([(rx, -W / 2), (hx, -W * 0.62), (hx, W * 0.62), (rx, W / 2)], 255)      # handle
    circ(hx, 0, R, 255); sw = R * 0.62                                                # open jaw
    poly([(hx - R * 0.15, -sw / 2), (hx + R * 1.2, -sw / 2 - R * 0.35), (hx + R * 1.2, sw / 2 + R * 0.35), (hx - R * 0.15, sw / 2)], 0)
    circ(hx - R * 0.15, 0, sw / 2, 0)
    circ(rx, 0, R * 0.9, 255); circ(rx, 0, R * 0.42, 0)                              # ring end
    return big.resize((S, S), Image.LANCZOS)

def compose(kind, c0, c1, mask, seed):
    bg = M.background(kind, c0, c1, seed).convert('RGBA')
    sh = Image.new('RGBA', (S, S), (0, 0, 0, 0)); sh.putalpha(mask.filter(ImageFilter.GaussianBlur(18)).point(lambda v: int(v * 0.75)))
    sh = sh.transform((S, S), Image.AFFINE, (1, 0, -10, 0, 1, -16))
    out = Image.alpha_composite(bg, sh); face = Image.new('RGBA', (S, S), (255, 255, 255, 0)); face.putalpha(mask)
    return Image.alpha_composite(out, face).convert('RGB')

def installer():
    m = uwa(); place(m, fit_w(text('Installer', 400), int(S * 0.54)), S / 2, 785)
    return compose('radial', (38, 70, 104), (4, 8, 16), m, 2001)

def patch_manager():
    m = Image.fromarray(np.maximum(np.asarray(uwa()), np.asarray(spanner(S / 2, 790, 640, 70))))
    return compose('radial', (40, 92, 84), (3, 12, 11), m, 2003)

def main():
    icons = [('installer/src/uwa_installer.ico', installer()), ('patch-manager/src/app.ico', patch_manager())]
    for rel, im in icons: M.write_ico(os.path.join(ROOT, rel), im)
    if '--preview' in sys.argv:
        sheet = Image.new('RGB', (2 * 270, 330), (255, 255, 255))
        for i, (_, im) in enumerate(icons):
            sheet.paste(im.resize((256, 256), Image.LANCZOS), (i * 270 + 7, 0))
            for j, n in enumerate((16, 32, 48)): sheet.paste(im.resize((n, n), Image.LANCZOS), (i * 270 + 17 + j * 64, 270))
        sheet.save(sys.argv[sys.argv.index('--preview') + 1])

if __name__ == '__main__':
    main()
