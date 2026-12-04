/***************************************************************
 * stage5.c: the Mandelbrot set at 320x256 in the bitmap mode of the
 * screen, a byte a point, with the keys of view.h to pan and zoom.
 *
 * The program writes 2 to the screen's mode word and reads it back
 * (nice_cpu's DEVICES.md §1.12). 2 means that the system has the
 * bitmap mode: the screen is then 320x256 points, each 4x4 pixels,
 * square, which fill the whole 1280x1024 of the screen's 32 rows. A
 * point is a byte, the index of its color in the palette, and a screen
 * word holds four. 0 means that it has not, as on NiceMonMEGA65 before
 * its V3.2 and on the Nexys4DDR: the program then says so on the
 * console and returns 1. Else it blanks the screen, writes the palette
 * of mandel.h, and draws. The top right corner has the label of
 * label.h, drawn in the points.
 *
 * The picture fills in a row of points at a time, and the keys work as
 * in stages 2 to 4: after each row the program reads the keys that
 * wait, starts a new picture on a key that moves the view, writes its
 * figures after a whole picture, and waits for a key. On q it shows
 * the text again, clears the screen, and returns. At the end of the
 * console's input it returns at once and leaves the screen and the
 * mode as they are.
 *
 * This program is for NICE only.
 *
 * Copyright (c) 2026 Michael Jørgensen. MIT license (see LICENSE).
 ***************************************************************/

#include <stdint.h>
#include <nice.h>
#include "mandel.h"
#include "label.h"
#include "report.h"
#include "view.h"

// Draws the picture of v. Returns VIEW_SAME when it is whole, or what
// a key that came before the end did: VIEW_MOVED or VIEW_QUIT.
static int draw(struct view *v)
{
    unsigned long iterations = 0;
    int max = v->max_iter;

    report_start();
    for (int y = 0; y < ROWS5; ++y)
    {
        int32_t b = view_im(v, y);
        unsigned addr = NICE_SCREEN + (unsigned) (COLS5 / 4 * y);
        int c;

        for (int x = 0; x < COLS5; x += 4)
        {
            unsigned p[4];

            for (int i = 0; i < 4; ++i)
            {
                int32_t r2;
                int count = mandel_escape(view_re(v, x + i), b, max, &r2);

                iterations += (unsigned long) count;
                p[i] = label_index5(x + i, y, mandel_index5(count, r2, max));
            }
            nice_poke(addr++, mandel_word5(p));
        }
        while ((c = nice_pollc()) >= 0)
        {
            int r = view_key(v, c);

            if (r != VIEW_SAME)
                return r;
        }
    }
    report_end("nice_mandelbrot stage 5: 320x256 bitmap", iterations);
    return VIEW_SAME;
}

int main(void)
{
    struct view v;
    int r;

    nice_poke(NICE_SCREEN_MODE, NICE_MODE_BITMAP);
    if (nice_peek(NICE_SCREEN_MODE) != NICE_MODE_BITMAP)
    {
        report_line("nice_mandelbrot stage 5: the screen has no bitmap mode, "
                    "which NiceMonMEGA65 has from V3.2 on, on the MEGA65");
        return 1;
    }
    // The text's words would show as points in the colors of the
    // palette until the picture covers them.
    for (unsigned i = 0; i < NICE_BITMAP_WORDS; ++i)
        nice_poke(NICE_SCREEN + i, 0);
    for (unsigned i = 0; i < PALETTE5_SIZE; ++i)
        nice_poke(NICE_PALETTE + i, mandel_palette5(i));

    view_init(&v, COLS5, ROWS5);
    do
    {
        r = draw(&v);
        while (r == VIEW_SAME)
        {
            int c = nice_getc();

            if (c < 0)
                return 0;
            r = view_key(&v, c);
        }
    } while (r == VIEW_MOVED);

    nice_poke(NICE_SCREEN_MODE, NICE_MODE_TEXT);
    nice_screen_clear();
    return 0;
}
