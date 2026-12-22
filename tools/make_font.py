#!/usr/bin/env python3
"""Turns the public domain font 6x10.bdf into components/espet/pet_font.h.

Get the font from https://www.cl.cam.ac.uk/~mgk25/ucs-fonts.html, then run:
    python3 tools/make_font.py 6x10.bdf > components/espet/pet_font.h
"""

import re
import sys

HEIGHT = 10
glyphs = {}
ascent = code = box = None
bitmap = []
for line in open(sys.argv[1], encoding="latin-1"):
    parts = line.split()
    if not parts:
        continue
    key = parts[0]
    if key == "FONT_ASCENT":
        ascent = int(parts[1])
    elif key == "ENCODING":
        code = int(parts[1])
    elif key == "BBX":
        box = list(map(int, parts[1:]))
    elif key == "BITMAP":
        bitmap = []
    elif key == "ENDCHAR":
        glyphs[code] = (box, bitmap)
    elif len(parts) == 1 and re.fullmatch("[0-9A-F]{2,4}", key):
        bitmap.append(int(key, 16) << (16 - 4 * len(key)))


def trimmed(code):
    (_, height, left, bottom), bits = glyphs[code]
    rows = [0] * HEIGHT
    top = ascent - (bottom + height)
    for i, value in enumerate(bits):
        if 0 <= top + i < HEIGHT:
            rows[top + i] = (value >> 8) >> left
    used = 0
    for row in rows:
        used |= row
    if not used:
        return 3, rows
    while not used & 0x80:
        rows = [row << 1 for row in rows]
        used = used << 1 & 0xFF
    return max(i + 1 for i in range(8) if used & (0x80 >> i)), rows


print("""// Text for the speech bubble: the 6x10 "misc-fixed" font, which is in the public domain
// (https://www.cl.cam.ac.uk/~mgk25/ucs-fonts.html), trimmed to the width of each letter.
// Made by tools/make_font.py. Covers ASCII and Latin-1, so accents and the degree sign work.
#pragma once
#include <stdint.h>

namespace pet_core {

constexpr int GLYPH_H = 10;
struct Glyph { uint8_t w, rows[GLYPH_H]; };

const Glyph GLYPHS[] = {""")
for code in [*range(32, 127), *range(160, 256)]:
    width, rows = trimmed(code)
    note = "" if code in (32, 92, 160, 173) else "  // " + chr(code)
    print("  {%d, {%s}}," % (width, ", ".join("0x%02X" % (r & 255) for r in rows)) + note)
print("};\n\n}  // namespace pet_core")
