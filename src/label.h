/***************************************************************
 * label.h: the label in the top right corner of stages 2 to 5, the
 * name and the version, such as "nice_mandelbrot V1.0".
 *
 * In stages 2 and 3 the label is drawn in the character ROM's glyphs,
 * which they copy into the font RAM, in white on black, after a blank.
 * Stages 4 and 5 show no font, so there it is drawn in their points,
 * in capitals of 3x5 points, white on black: NICE_MANDELBROT V1.0. It
 * covers the cells or the pixels at the end of the top row, whose
 * points are still computed, so the iterations are those of the whole
 * picture.
 *
 * The same code runs on NICE and on the host, so that the host's
 * screen words have the label too.
 *
 * Copyright (c) 2026 Michael Jørgensen. MIT license (see LICENSE).
 ***************************************************************/

#ifndef LABEL_H
#define LABEL_H

#include <stdint.h>

// The version, from git describe or the release tag: build/gen/version.c,
// which the Makefile writes.
extern const char nice_mandelbrot_version[];

// The character of the label at cell (row, col) of the 80x25 screen, or
// 0 where the label is not.
char label_char(int row, int col);

// The screen word of cell (row, col): the label's where it is, and word
// elsewhere.
uint32_t label_cell(int row, int col, uint32_t word);

// Stages 4 and 5: whether the point (x, y) of a screen cols points
// wide, COLS4 in the chunky mode and COLS5 in the bitmap mode, is in
// the label, and if so, whether it is set, white, rather than clear,
// black. LABEL_NONE where the label is not.
#define LABEL_NONE  (-1)
#define LABEL_ROWS4 7
int label_bit(int x, int y, int cols);

// Stage 4: the pixel word of (x, y): the label's where it is, and word
// elsewhere.
uint32_t label_pixel(int x, int y, uint32_t word);

// Stage 5: the palette index of (x, y): the label's, INDEX5_WHITE or
// INDEX5_BLACK, where it is, and index elsewhere.
unsigned label_index5(int x, int y, unsigned index);

#endif
