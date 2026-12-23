#!/usr/bin/env python3
"""Makes the moving pictures of the README from the pet's real code. Needs g++ and Pillow.

python3 tools/make_pictures.py
"""

import ast
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw

ROOT = Path(__file__).parent.parent
OUT = ROOT / "pictures"
SEE_THROUGH = (255, 0, 255)
GAP = 8

tree = ast.parse((ROOT / "components/espet/__init__.py").read_text())
NAMES = {
    n.targets[0].id: ast.literal_eval(n.value)
    for n in tree.body
    if isinstance(n, ast.Assign) and n.targets[0].id in ("BEHAVIOURS", "COLORS", "EYES", "HATS", "BACKGROUNDS", "ANIMATIONS")
}


def film(tool, animation, seconds, say=None, start=0, behaviour="companion", background="plain",
         color=None, eyes=None, hat=None, size=(240, 240), round_=False):
    def number(kind, name):
        return -1 if name is None else NAMES[kind].index(name)

    command = [
        tool, *size, int(round_), number("BEHAVIOURS", behaviour), number("COLORS", color), number("EYES", eyes),
        number("HATS", hat), number("BACKGROUNDS", background), number("ANIMATIONS", animation), start, seconds,
    ]  # fmt: skip
    raw = subprocess.check_output([str(c) for c in command] + ([say] if say else []))
    step = size[0] * size[1] * 3
    frames = [Image.frombytes("RGB", size, raw[i:i + step]) for i in range(0, len(raw), step)]
    if not round_:  # rounded corners, like a small screen
        mask = Image.new("1", size, 1)
        ImageDraw.Draw(mask).rounded_rectangle((0, 0, size[0] - 1, size[1] - 1), 14, fill=0)
        for f in frames:
            f.paste(SEE_THROUGH, mask=mask)
    return frames


def save(name, films, columns, shrink=1):
    """Puts films next to each other. They must last equally long."""
    films = [[f.resize((f.width // shrink, f.height // shrink), Image.NEAREST) for f in film_] for film_ in films]
    w, h = films[0][0].size
    rows = (len(films) + columns - 1) // columns
    size = (columns * (w + GAP) - GAP, rows * (h + GAP) - GAP)
    frames = []
    for i in range(min(len(f) for f in films)):
        sheet = Image.new("RGB", size, SEE_THROUGH)
        for n, f in enumerate(films):
            sheet.paste(f[i], (n % columns * (w + GAP), n // columns * (h + GAP)))
        frames.append(sheet)
    # One palette for all the frames, with exact colours: pixel art looks dirty when they are approximated
    colors = sorted({c for f in frames for _, c in f.getcolors(1 << 24)} - {SEE_THROUGH})
    if len(colors) > 255:
        palette_of = Image.new("RGB", (len(colors), 1))
        palette_of.putdata(colors)
        table = palette_of.quantize(255, dither=Image.Dither.NONE)
        flat = table.getpalette()[:255 * 3]
    else:
        flat = [v for c in colors for v in c]
    flat += [0] * (255 * 3 - len(flat)) + list(SEE_THROUGH)
    palette = Image.new("P", (1, 1))
    palette.putpalette(flat)
    out = [f.quantize(palette=palette, dither=Image.Dither.NONE) for f in frames]
    OUT.mkdir(exist_ok=True)
    out[0].save(OUT / name, save_all=True, append_images=out[1:], duration=67, loop=0, transparency=255, disposal=2)
    print(name, size, len(out), "frames", (OUT / name).stat().st_size // 1024, "kB")


with tempfile.TemporaryDirectory() as folder:
    tool = f"{folder}/film"
    subprocess.check_call(["g++", "-std=c++20", "-O2", str(ROOT / "tools/film.cpp"), "-o", tool])

    save("behaviours.gif", [
        film(tool, "shiver", 4.6, "Brr, the kitchen is a bit cold.", background="room"),
        film(tool, "shiver", 4.6, "PENGUINS! In the kitchen!", behaviour="drama_queen", background="room"),
        film(tool, "shiver", 4.6, "Kitchen. Winter mind.", behaviour="zen_plant", background="room"),
    ], 3)

    save("animations.gif", [
        film(tool, a, 4.4, start=start, background=b, color=c, hat=h)
        for a, start, b, c, h in (
            ("welcome_home", 0, "room", "pink", "beanie"),
            ("bubble_gum", 0.4, "meadow", "sun", "none"),
            ("stale_air", 0.8, "plain", "mint", "leaf"),
            ("umbrella", 0.8, "sakura", "sky", "none"),
            ("snack", 0, "beach", "coral", "crown"),
            ("disco", 0.5, "cyberpunk", "lilac", "none"),
            ("ghost", 1, "space", "snow", "top_hat"),
            ("birthday", 1.6, "winter", "mint", "party"),
        )
    ], 4, shrink=2)

    save("round.gif", [
        film(tool, "relieved", 4.4, "\U0001F60C The office is 21°C, the perfect temperature.", background="meadow", round_=True, color="sky"),
        film(tool, "sunbathe", 4.4, start=0.8, background="beach", round_=True, color="sun", hat="none"),
    ], 2)
