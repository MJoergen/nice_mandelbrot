#!/usr/bin/env python3
"""Draw a screen, as niceemu dumps it, as a PNG of the MEGA65's screen.

    screenshot.py DUMP PNG

DUMP has the words of niceemu -d 0xFFFF0000:20480 -d 0xFFFE0000:8192
-d 0xFFFFFF87:1 -d 0xFFFD2000:256, the screen, the font RAM, the mode
word, and the palette (tools/words.py reads them). In the text, mode 0, each 80x25 cell is 16x32 pixels, its glyph's set pixels in the foreground color
(bits 19..8), and its clear ones in the background color (bits
31..20). The colors are 12 bits, red, green, blue. A row of a glyph
is a word, the leftmost pixel in bit 15 (nice_cpu's SYSTEM.md §1.8).
In the chunky mode, mode 1, each of the 160x100 words is a square of
8x8 pixels in its bits 31..20 (nice_cpu's DEVICES.md §1.10). These
are 1280x800, the 25 rows that stages 2 to 4 draw. In the bitmap mode,
mode 2, the picture is 1280x1024: each byte of the 320x256 is a square
of 4x4 pixels in the color of its index in the palette, 0x00RRGGBB, and
the leftmost of a word's four is bits 7..0 (nice_cpu's DEVICES.md
§1.12).

Copyright (c) 2026 Michael Jørgensen. MIT license (see LICENSE).
"""

import sys

from PIL import Image

from words import read_dump

COLS, ROWS, CELL_W, CELL_H = 80, 25, 16, 32
SCREEN, FONT_RAM, MODE = 0xFFFF0000, 0xFFFE0000, 0xFFFFFF87
PIXEL_COLS, PIXEL_ROWS, PIXEL = 160, 100, 8
PALETTE, BITMAP_COLS, BITMAP_ROWS, BITMAP_PIXEL = 0xFFFD2000, 320, 256, 4


def rgb(color):
    return tuple(((color >> shift) & 0xF) * 17 for shift in (8, 4, 0))


def main():
    if len(sys.argv) != 3:
        sys.exit(f"usage: {sys.argv[0]} DUMP PNG")
    words = read_dump(sys.argv[1])
    if words.get(MODE, 0) == 2:
        img = Image.new("RGB", (BITMAP_COLS, BITMAP_ROWS))
        px = img.load()
        for y in range(BITMAP_ROWS):
            for x in range(BITMAP_COLS):
                index = words[SCREEN + BITMAP_COLS // 4 * y + x // 4] >> (8 * (x % 4)) & 0xFF
                color = words[PALETTE + index]
                px[x, y] = (color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF)
        img = img.resize((BITMAP_COLS * BITMAP_PIXEL, BITMAP_ROWS * BITMAP_PIXEL), Image.NEAREST)
        img.save(sys.argv[2], optimize=True)
        return
    img = Image.new("RGB", (COLS * CELL_W, ROWS * CELL_H))
    px = img.load()
    if words.get(MODE, 0) == 1:
        for i in range(PIXEL_COLS * PIXEL_ROWS):
            color = rgb(words[SCREEN + i] >> 20)
            x0, y0 = i % PIXEL_COLS * PIXEL, i // PIXEL_COLS * PIXEL
            for r in range(PIXEL):
                for c in range(PIXEL):
                    px[x0 + c, y0 + r] = color
        img.save(sys.argv[2], optimize=True)
        return
    for i in range(COLS * ROWS):
        word = words[SCREEN + i]
        fg, bg = rgb(word >> 8 & 0xFFF), rgb(word >> 20)
        x0, y0 = i % COLS * CELL_W, i // COLS * CELL_H
        for r in range(CELL_H):
            bits = words[FONT_RAM + 32 * (word & 0xFF) + r]
            for c in range(CELL_W):
                px[x0 + c, y0 + r] = fg if bits >> (15 - c) & 1 else bg
    img.save(sys.argv[2], optimize=True)


if __name__ == "__main__":
    main()
