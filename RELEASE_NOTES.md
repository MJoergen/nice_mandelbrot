# Release notes

The releases of nice_mandelbrot, newest first. Each section lists the
changes since the one before that a user of the file can see.
[docs/RELEASE.md](https://github.com/MJoergen/nice_mandelbrot/blob/main/docs/RELEASE.md)
says how a release is made.

A release is named `Vmajor.minor`, and its file is
`nice_mandelbrot_major.minor.bin` ([README.md](README.md#download)).
Each section names the nice_cpu tag the release is built with, and the
NiceMonMEGA65 release it was checked on.

## V2.0 (2026-12-20)

The pictures of V1.3, built for NiceMonMEGA65 V4.0, which runs a program
at `0x40000`, where it was at `0x8000`. A new major version, as the files
of V2.0 run only under NiceMonMEGA65 V4.0 or later, and those of V1.3
only under older releases.

**What it needs**

- NiceMonMEGA65 V4.0 or later. Copy `nice_mandelbrot_2.0.bin` into the
  folder `NICE` of the SD card, and at BASIC's `READY.` type
  `RUN "NICE_MANDELBROT_2.0.BIN"`, or `LOAD` it and `SYS 0x40000`.
- `nice_mandelbrot_2.0.bin`, stage 5 in the bitmap mode, and
  `nice_mandelbrot_2.0_stage4.bin`, stage 4 in the chunky mode, are for
  the MEGA65. On the Nexys4DDR, which has neither mode, they say so and
  return.
- `nice_mandelbrot_2.0_stage3.bin`, with the octants, is for the MEGA65
  and the Nexys4DDR.
- Under NiceMonMEGA65 V3.5 or before, take the files of V1.3.

**What changed**

- The files start at `0x40000`, as nice_cpu V4.0 builds a program
  under a monitor
  ([nice_cpu#257](https://github.com/MJoergen/nice_cpu/issues/257)).
  The pictures, the keys, and the times are those of V1.3: the whole
  set takes some 0.78 s on the MEGA65 in stage 5.

Built with nice_cpu V4.0. Checked on the MEGA65 R6 under NiceMonMEGA65
V4.0.1, and stage 3, with and without keys, on the Nexys4DDR under the
same release, where stages 4 and 5 say that its screen has no mode for
them.

## V1.3 (2026-12-13)

The Mandelbrot set at 320×256 in the bitmap mode of the screen, twice as
fine in each direction as V1.2, over the whole screen, and in smooth
colors. The keys are those of V1.2.

**What it needs**

- `nice_mandelbrot_1.3.bin` needs NiceMonMEGA65 V3.2 or later, on the
  MEGA65, whose screen has the bitmap mode. Copy it into the folder
  `NICE` of the SD card, and at BASIC's `READY.` type
  `RUN "NICE_MANDELBROT_1.3.BIN"`. Without the mode, as under an older
  release or on the Nexys4DDR, it says so and returns.
- `nice_mandelbrot_1.3_stage4.bin` is V1.2's picture, in the chunky mode,
  for NiceMonMEGA65 V2.3 or later, on the MEGA65.
- `nice_mandelbrot_1.3_stage3.bin` is V1.1's picture, with the octants,
  for NiceMonMEGA65 V2.1 or later, on the MEGA65 and the Nexys4DDR.
- Before NiceMonMEGA65 V2.2.1, which starts in BASIC, type
  `load` and the file's name, then `r`, instead of `RUN`.

**What changed**

- The file is stage 5: 320×256 points, each 4×4 pixels, which fill the
  1280×1024 of the screen's 32 rows. The imaginary part now runs from
  −1.2 to 1.2 at the start. The whole set takes some 0.79 s on the
  MEGA65 (51 million instructions).
- The colors are smooth: they go through those of V1.2 in 254 steps,
  without bands.
- A pan moves 32 points, still a tenth of the width. The deepest zoom is
  17 zooms in, where the points are as close as at V1.2's 18. A view all
  inside a small copy of the set there can take about a minute, and a key
  that moves the view still starts the new picture within some 0.3 s.
- A release has three files: V1.2's stage 4 is there too, as
  `nice_mandelbrot_1.3_stage4.bin`.

Built with nice_cpu V3.3. Checked on the MEGA65 under a development
build of NiceMonMEGA65 after its V3.3, which calls itself V3.3.1.

## V1.2 (2026-11-21)

The Mandelbrot set at 160×100 in the chunky mode of the screen: each
point in its own color, so the picture is exact also along the border
of the set. The keys are those of V1.1.

**What it needs**

- `nice_mandelbrot_1.2.bin` needs the monitor of NiceMonMEGA65 V2.3 or
  later, on the MEGA65, whose screen has the chunky mode. Copy it into
  the folder `NICE` of the SD card, and type `load
  nice_mandelbrot_1.2.bin`, then `r`. Without the mode, as under an
  older monitor or on the Nexys4DDR, it says so on the monitor's line
  and returns.
- `nice_mandelbrot_1.2_stage3.bin` is V1.1's picture, with the octants,
  for NiceMonMEGA65 V2.1 or later, on the MEGA65 and the Nexys4DDR.

**What changed**

- The file is stage 4: 160×100 points, each 8×8 pixels, one screen word
  a point ([#1](https://github.com/MJoergen/nice_mandelbrot/issues/1)).
  The points, the zooms, and the pans are those of V1.1, without the
  approximate colors of its cells near the border. The whole set takes
  some 0.15 s on the MEGA65 (9.9 million instructions).
- The label in the top right corner is drawn in the points, in capitals:
  `NICE_MANDELBROT V1.2`.
- A release has two files: stage 3 is there too, as
  `nice_mandelbrot_1.2_stage3.bin`.

Built with nice_cpu V2.3. Checked on the MEGA65 under NiceMonMEGA65
V2.4.

## V1.1 (2026-11-15)

The Mandelbrot set at 160×100, twice as fine in each direction as V1.0,
with the same keys.

**What it needs**

- The monitor of NiceMonMEGA65 V2.1 or later, as V1.0. Copy
  `nice_mandelbrot_1.1.bin` into the folder `NICE` of the SD card, and
  type `load nice_mandelbrot_1.1.bin`, then `r`.

**What changed**

- The file is stage 3: 160×100 points, each 8×8 pixels, square, eight
  to a character cell, drawn with a font of the 128 octants in the font
  RAM ([#1](https://github.com/MJoergen/nice_mandelbrot/issues/1)).
  The whole set takes some 0.16 s on the MEGA65 (10.6 million
  instructions).
- A cell has only two colors. Where its eight points have more, near
  the border of the set, the others are drawn in the nearer of the two,
  so the picture is approximate there.
- A pan moves 16 points, still a tenth of the width. Each zoom shows the
  same part of the plane as in V1.0, and the deepest is 18 zooms in.

Built with nice_cpu V2.1. Checked on the MEGA65 under NiceMonMEGA65
V2.1.

## V1.0 (2026-11-15)

The first release: the Mandelbrot set at 80×50 on the MEGA65, with pan
and zoom.

**What it needs**

- The monitor of NiceMonMEGA65 V2.1 or later, whose `load` takes the
  file's long name. Copy `nice_mandelbrot_1.0.bin` into the folder
  `NICE` of the SD card, and type `load nice_mandelbrot_1.0.bin`, then
  `r`.

**What it does**

- The whole set, 80×50 points, each 16×16 pixels, drawn in some 0.05 s
  (2.4 million instructions in niceemu).
- The cursor keys pan by a tenth of the width; `+` and `-` zoom in and
  out, twice, about the middle, down to 19 zooms in; `0` shows the whole
  set again, and `q` returns to the monitor.
- After each picture, the iterations, cycles, instructions, and
  microseconds it took go to the monitor's line.
- The top right corner shows the name and the version.

Stages 3 and 4, at 160×50 and 160×100
([#1](https://github.com/MJoergen/nice_mandelbrot/issues/1)), are for
a later release.

Built with nice_cpu V2.1. Checked on the MEGA65 under NiceMonMEGA65
V2.1.

After the release, it also ran on the Nexys4DDR under NiceMonMEGA65
V2.1, from the SD card.
