#!/usr/bin/env python3
"""Generates the launcher icons wizardry-1.ico ... wizardry-7.ico.

(wizardry-gold.ico is not generated: the Gold launcher keeps its original icon, see the launcher README.)

- background: a smooth colour gradient per game with a very fine grain from a fixed random seed
  (drawn by this script);
- on top, the number in white with a soft shadow, set in the Pirata One typeface
  (fonts/PirataOne-Regular.ttf, unmodified, (c) 2012 Rodrigo Fuenzalida and Nicolas Massi,
  SIL Open Font License 1.1 - see fonts/OFL-PirataOne.txt). Its blackletter shapes are close to
  the lettering of the classic Wizardry logo. No third-party image is used.
The colours are the series' "image colours" chosen for this project from the games' packaging.

Each .ico holds 16, 24, 32, 48, 64 and 128 px 32-bit BMP images and a 256 px PNG image (the same
layout as the earlier icons, so the images can also be swapped inside already-built launchers).

usage: python3 make_icons.py <output dir> [--font PirataOne-Regular.ttf] [--preview preview.png]
needs: Pillow (with FreeType), numpy
"""
import io, math, struct, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

# name, label, background type, colours (centre/top-left -> edge/bottom-right)
GAMES = [
    ('wizardry-1',    '1',    'radial', (24, 96, 38),   (0, 12, 6)),     # green
    ('wizardry-2',    '2',    'linear', (222, 222, 216), (86, 89, 86)),   # silver
    ('wizardry-3',    '3',    'radial', (20, 64, 114),  (1, 8, 22)),     # blue
    ('wizardry-4',    '4',    'radial', (208, 12, 16),  (33, 0, 2)),     # crimson
    ('wizardry-5',    '5',    'radial', (234, 78, 10),  (60, 2, 1)),     # orange-red
    ('wizardry-6',    '6',    'linear', (242, 210, 140), (82, 50, 16)),  # gold / parchment
    ('wizardry-7',    '7',    'radial', (126, 36, 152), (13, 2, 23)),    # purple
]
SIZES_BMP = (16, 24, 32, 48, 64, 128)
S = 1024   # master size
SS = 4     # supersampling for the pen strokes
FACE = (255, 255, 255)


def background(kind, c0, c1, seed):
    y, x = np.mgrid[0:S, 0:S].astype(np.float32) / (S - 1)
    if kind == 'radial':
        t = np.sqrt((x - 0.5) ** 2 + (y - 0.47) ** 2) / 0.72
        t = np.clip(t, 0, 1) ** 0.85
    else:   # light from the top-left
        t = np.clip((x * 0.35 + y * 0.65), 0, 1) ** 1.1
    a = np.array(c0, np.float32); b = np.array(c1, np.float32)
    img = a[None, None, :] * (1 - t[..., None]) + b[None, None, :] * t[..., None]
    rng = np.random.default_rng(seed)
    # paper grain: fine noise + soft blotches, both from the fixed seed
    fine = rng.normal(0, 1, (S, S)).astype(np.float32)
    blot = Image.fromarray(((rng.random((S // 16, S // 16)) * 255).astype(np.uint8))).resize((S, S), Image.BICUBIC)
    blot = (np.asarray(blot, np.float32) / 255 - 0.5)
    lum = img.mean(axis=2, keepdims=True)
    amp = 3.0 + lum / 255 * 6.0
    fine = Image.fromarray(np.clip(fine * 40 + 128, 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(1.2))
    fine = np.asarray(fine, np.float32) / 40 - 3.2
    img = img + fine[..., None] * amp * 0.45 + blot[..., None] * amp * 0.6
    return Image.fromarray(np.clip(img, 0, 255).astype(np.uint8), 'RGB')


# ---- lettering: Pirata One (SIL OFL 1.1) -----------------------------------------------------
from PIL import ImageFont
FONT = None   # path set from the command line

def text_mask(text, px):
    f = ImageFont.truetype(FONT, px)
    l, t, r, b = f.getbbox(text)
    m = Image.new('L', (r - l + 40, b - t + 40), 0)
    ImageDraw.Draw(m).text((20 - l, 20 - t), text, font=f, fill=255)
    return m.crop(m.getbbox())

def label_mask(label):
    if len(label) == 1:
        g = text_mask(label, 1000); h = 720; g = g.resize((max(1, round(g.width * h / g.height)), h), Image.LANCZOS)
    else:
        g = text_mask(label, 500); w = int(S * 0.84)
        g = g.resize((w, max(1, round(g.height * w / g.width))), Image.LANCZOS)
    m = Image.new('L', (S, S), 0); m.paste(g, ((S - g.width) // 2, (S - g.height) // 2 + 8)); return m


def master(i):
    name, label, kind, c0, c1 = GAMES[i]
    bg = background(kind, c0, c1, 1000 + i).convert('RGBA')
    mask = label_mask(label)
    sh = Image.new('RGBA', (S, S), (0, 0, 0, 0)); sh.putalpha(mask.filter(ImageFilter.GaussianBlur(18)).point(lambda v: int(v * 0.75)))
    sh = sh.transform((S, S), Image.AFFINE, (1, 0, -10, 0, 1, -16))
    out = Image.alpha_composite(bg, sh)
    face = Image.new('RGBA', (S, S), FACE + (0,)); face.putalpha(mask)
    return Image.alpha_composite(out, face).convert('RGB')


def bmp_entry(img):
    n = img.size[0]
    rgba = img.convert('RGBA')
    px = np.asarray(rgba)[::-1, :, [2, 1, 0, 3]].copy()   # bottom-up BGRA
    px[..., 3] = 255
    header = struct.pack('<IiiHHIIiiII', 40, n, n * 2, 1, 32, 0, n * n * 4, 0, 0, 0, 0)
    mask_row = ((n + 31) // 32) * 4
    return header + px.tobytes() + b'\0' * (mask_row * n)


def png_entry(img):
    out = io.BytesIO(); img.save(out, 'PNG', optimize=True); return out.getvalue()


def write_ico(path, m):
    blobs = []
    for n in SIZES_BMP:
        im = m.resize((n, n), Image.LANCZOS)
        if n <= 32: im = im.filter(ImageFilter.UnsharpMask(radius=0.6, percent=60, threshold=0))
        blobs.append((n, bmp_entry(im)))
    blobs.append((256, png_entry(m.resize((256, 256), Image.LANCZOS))))
    head = struct.pack('<HHH', 0, 1, len(blobs)); off = 6 + 16 * len(blobs); dirs = b''; data = b''
    for n, b in blobs:
        dirs += struct.pack('<BBBBHHII', n % 256, n % 256, 0, 0, 1, 32, len(b), off + len(data)); data += b
    open(path, 'wb').write(head + dirs + data)


def main():
    global FONT
    out = sys.argv[1]
    import os
    FONT = (sys.argv[sys.argv.index('--font') + 1] if '--font' in sys.argv
            else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fonts', 'PirataOne-Regular.ttf'))
    prev = sys.argv[sys.argv.index('--preview') + 1] if '--preview' in sys.argv else None
    tiles = []
    for i, g in enumerate(GAMES):
        m = master(i)
        write_ico(f'{out}/{g[0]}.ico', m)
        tiles.append(m)
    if prev:
        try:                      # the original Gold icon, if it is in the output folder
            g = Image.open(f'{out}/wizardry-gold.ico'); g.size = (256, 256); tiles.append(g.convert('RGB'))
        except OSError:
            pass
        sheet = Image.new('RGB', (8 * 260, 260 + 70), (255, 255, 255))
        for i, m in enumerate(tiles):
            sheet.paste(m.resize((256, 256), Image.LANCZOS), (i * 260, 0))
            for j, n in enumerate((16, 32, 48)):
                sheet.paste(m.resize((n, n), Image.LANCZOS), (i * 260 + 10 + j * 60, 268))
        sheet.save(prev)


if __name__ == '__main__':
    main()
