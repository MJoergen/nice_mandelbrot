/***************************************************************
 * mandel.c: the Mandelbrot iteration, in 32-bit fixed point.
 *
 * One iteration, with z = x + iy and c = a + ib, is
 *
 *     x2 = x*x, y2 = y*y
 *     if x2 + y2 > 4 then stop
 *     y  = 2*x*y + b
 *     x  = x2 - y2 + a
 *
 * On NICE each of the three products goes through the math unit: write
 * the operands A and B, read SMUL_HI and SMUL_LO, the signed 64-bit
 * product, and shift it back by FRAC bits. The order x*x, x*y, y*y
 * changes one operand at a time, so the three products take four
 * writes, not six. 2*x*y is shifted by one bit less, which keeps its
 * last bit. On the host the same products are computed in C.
 *
 * Before the loop, a point in the main cardioid or in the period-2
 * bulb, the disc left of it, is given max at once. Those points never
 * escape, and they are most of the points that reach max, so the test
 * saves most of the time of a view of the whole set. With q =
 * (a - 1/4)^2 + b^2 the cardioid is q (q + a - 1/4) <= b^2 / 4, and the
 * bulb is (a + 1)^2 + b^2 <= 1/16. Each is tested only inside a box
 * around it, where the products cannot overflow.
 *
 * Near the cusp of the cardioid, at a = 1/4, all of q, a - 1/4, and b
 * are tiny, and their products round to 0, so a point just outside
 * would pass a test of <=. The cardioid's test therefore has a margin
 * of 4 in the last bit: such points are iterated, as are the points
 * just inside, and each point that passes never reaches |z| > 2 in the
 * fixed point either (checked on the host over dense grids at the
 * cusp, at the pinch at a = -3/4, at the edges of the bulb, and at
 * random points of both boxes, with 1472 iterations).
 *
 * Copyright (c) 2026 Michael Jørgensen. MIT license (see LICENSE).
 ***************************************************************/

#include "mandel.h"

#ifdef __wasm__

#include <nice.h>

#define MPU_A       0xFFFFFF20u
#define MPU_B       0xFFFFFF21u
#define MPU_SMUL_LO 0xFFFFFF22u
#define MPU_SMUL_HI 0xFFFFFF23u

#define SET_A(v) nice_poke(MPU_A, (unsigned) (v))
#define SET_B(v) nice_poke(MPU_B, (unsigned) (v))
// A * B, shifted right by s bits, 0 < s < 32. A read of the math unit
// has no side effect, so the order of the two reads does not matter.
#define PROD(s)  ((int32_t) (nice_peek(MPU_SMUL_HI) << (32 - (s)) | \
                             nice_peek(MPU_SMUL_LO) >> (s)))

#else

static int32_t mpu_a, mpu_b;
#define SET_A(v) (mpu_a = (v))
#define SET_B(v) (mpu_b = (v))
// The same bits as on NICE: the arithmetic shift of the 64-bit product,
// truncated to 32 bits.
#define PROD(s)  ((int32_t) (uint32_t) ((int64_t) mpu_a * mpu_b >> (s)))

#endif

// The boxes around the cardioid, a from -3/4 to 3/8 and |b| <= 2/3,
// and around the bulb, a from -5/4 to -3/4 and |b| <= 1/4.
#define CARD_A_MIN FIX(-3, 4)
#define CARD_A_MAX FIX(3, 8)
#define CARD_B_MAX FIX(2, 3)
#define BULB_A_MIN FIX(-5, 4)
#define BULB_B_MAX FIX(1, 4)
#define CARD_MARGIN 4

// Whether c = a + ib is in the main cardioid or the period-2 bulb.
static int in_main(int32_t a, int32_t b)
{
    int32_t abs_b = b < 0 ? -b : b;

    if (a >= CARD_A_MIN && a <= CARD_A_MAX && abs_b <= CARD_B_MAX)
    {
        int32_t x = a - FIX(1, 4);

        SET_A(x);
        SET_B(x);
        int32_t x2 = PROD(FRAC);
        SET_A(b);
        SET_B(b);
        int32_t b2 = PROD(FRAC);
        int32_t q = x2 + b2;

        SET_A(q);
        SET_B(q + x);
        return PROD(FRAC) < (b2 >> 2) - CARD_MARGIN;
    }
    if (a >= BULB_A_MIN && a < CARD_A_MIN && abs_b <= BULB_B_MAX)
    {
        int32_t x = a + FIX(1, 1);

        SET_A(x);
        SET_B(x);
        int32_t x2 = PROD(FRAC);
        SET_A(b);
        SET_B(b);
        return x2 + PROD(FRAC) <= FIX(1, 16);
    }
    return 0;
}

// The count, and |z|^2 at the escape in *r2. Inlined in both of the
// functions below, so that mandel_count keeps no r2.
static inline __attribute__((always_inline))
int escape(int32_t a, int32_t b, int max, int32_t *r2)
{
    int32_t x = 0, y = 0;
    int n;

    *r2 = 0;
    if (in_main(a, b))
        return max;

    for (n = 0; n < max; ++n)
    {
        SET_A(x);
        SET_B(x);
        int32_t x2 = PROD(FRAC);
        SET_A(y);
        int32_t xy2 = PROD(FRAC - 1);
        SET_B(y);
        int32_t y2 = PROD(FRAC);

        if (x2 + y2 > FOUR)
        {
            *r2 = x2 + y2;
            break;
        }
        y = xy2 + b;
        x = x2 - y2 + a;
    }
    return n;
}

int mandel_count(int32_t a, int32_t b, int max)
{
    int32_t r2;

    return escape(a, b, max, &r2);
}

int mandel_escape(int32_t a, int32_t b, int max, int32_t *r2)
{
    return escape(a, b, max, r2);
}

// The colors of the counts outside the set, which repeat every 16:
// from dark blue through white to orange and dark red.
static const uint16_t palette[16] =
{
    0x117, 0x22A, 0x33C, 0x44E, 0x66F, 0x88F, 0xAAF, 0xCCF,
    0xFFE, 0xFEA, 0xFC6, 0xFA3, 0xE82, 0xC51, 0x931, 0x624
};

uint32_t mandel_color(int count, int max)
{
    if (count >= max)
        return 0x000;           // In the set: black
    return palette[count % 16];
}

// log2(1 + i/32), i = 0 to 32, with 16 fraction bits.
static const uint32_t log2_table[33] =
{
    0, 2909, 5732, 8473, 11136, 13727, 16248, 18704, 21098, 23433, 25711,
    27936, 30109, 32234, 34312, 36346, 38336, 40286, 42196, 44068, 45904,
    47705, 49472, 51207, 52911, 54584, 56229, 57845, 59434, 60997, 62534,
    64047, 65536
};

// log2 of v > 0, a number of the fixed point, with 16 fraction bits:
// the position of the highest bit, and the bits below it, which make
// the mantissa m in [1, 2), from the table, between two of its entries
// in a straight line. It is within 2/10000 of log2, and the same on
// NICE and on the host, as the products are below 2^28.
static int32_t log2_fix(int32_t v)
{
    int p = 30;
    uint32_t t, i, r;

    while (!(v >> p & 1))
        --p;
    t = ((uint32_t) v << (30 - p)) & 0x3FFFFFFFu;   // m - 1, 30 bits
    i = t >> 25;                                   // The top 5
    r = t >> 9 & 0xFFFFu;                          // The next 16
    return (int32_t) ((p - FRAC) * 65536
                      + log2_table[i]
                      + (int32_t) ((log2_table[i + 1] - log2_table[i]) * r >> 16));
}

unsigned mandel_index5(int count, int32_t r2, int max)
{
    int32_t nu;

    if (count >= max)
        return INDEX5_BLACK;
    // nu = count + 1 - log2(log2 |z|), with 16 fraction bits. log2 |z|
    // is half of log2(r2), from 1 to 3, and as a number of the fixed
    // point it is log2(r2) << (FRAC - 16 - 1).
    nu = (count + 1) * 65536 - log2_fix(log2_fix(r2) << (FRAC - 17));
    // The place in the cycle of PERIOD5 counts, 20 bits, onto the
    // INDEX5_COLORS indexes from 1.
    return 1u + (((uint32_t) nu & 0xFFFFFu) * INDEX5_COLORS >> 20);
}

// Component s of 12-bit color c as a byte, n * 0x11 (nice_cpu's
// DEVICES.md §1.1).
static uint32_t component(uint32_t c, int s)
{
    return (c >> (4 * s) & 0xF) * 0x11u;
}

uint32_t mandel_palette5(unsigned i)
{
    uint32_t t, w, c0, c1, color = 0;

    if (i == INDEX5_WHITE)
        return 0xFFFFFFu;
    if (i == INDEX5_BLACK || i > INDEX5_COLORS)
        return 0;
    // Index i is at t = PERIOD5 (i - 1) / INDEX5_COLORS counts in the
    // cycle, with 8 fraction bits: between the 16 colors of
    // mandel_color for the counts j and j + 1, at w / 256 of the way.
    t = (i - 1) * PERIOD5 * 256 / INDEX5_COLORS;
    w = t & 0xFF;
    c0 = palette[t >> 8];
    c1 = palette[((t >> 8) + 1) % 16];
    for (int s = 2; s >= 0; --s)
        color = color << 8
              | ((256 - w) * component(c0, s) + w * component(c1, s) + 128) >> 8;
    return color;
}

// The square of the distance in RGB of two 12-bit colors.
static int distance(uint32_t c1, uint32_t c2)
{
    int d = 0;

    for (int shift = 0; shift < 12; shift += 4)
    {
        int e = (int) (c1 >> shift & 0xF) - (int) (c2 >> shift & 0xF);
        d += e * e;
    }
    return d;
}

uint32_t mandel_cell3(const int count[8], int max)
{
    uint32_t color[8], fg, bg;
    int freq[8], first = 0, second = -1;
    unsigned pattern = 0;

    for (int i = 0; i < 8; ++i)
        color[i] = mandel_color(count[i], max);
    for (int i = 0; i < 8; ++i)
    {
        freq[i] = 0;
        for (int j = 0; j < 8; ++j)
            freq[i] += color[j] == color[i];
    }
    for (int i = 1; i < 8; ++i)
        if (freq[i] > freq[first])
            first = i;
    for (int i = 0; i < 8; ++i)
        if (color[i] != color[first] && (second < 0 || freq[i] > freq[second]))
            second = i;

    // fg and bg are the two colors; the points in fg make the pattern.
    fg = color[first];
    bg = second < 0 ? fg : color[second];
    for (int i = 0; i < 8; ++i)
        if (color[i] == fg
            || (color[i] != bg && distance(color[i], fg) <= distance(color[i], bg)))
            pattern |= 0x80u >> i;

    // The top left point in the foreground.
    if (!(pattern & 0x80u))
    {
        uint32_t t = fg;

        fg = bg;
        bg = t;
        pattern ^= 0xFFu;
    }
    return mandel_word(bg, fg, pattern);
}
