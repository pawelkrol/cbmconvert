cbmconvert
==========

`cbmconvert` is a versatile suite of tools providing
conversion utilities for various [Commodore 64] graphic
formats.

It accepts [Advanced Art Studio], [Art Studio],
[FacePainter], [FLI Designer], [Fun Painter], [Gunpaint],
[KoalaPainter], [PNG] files on the input.

It can produce [Advanced Art Studio], [Art Studio],
[FacePainter], [KoalaPainter], [PNG] files on the output.

Conversions between [Commodore 64] and [PNG] graphic
formats are performed using one of the available colour
palettes: [Colodore], PALette 6569R5, [Pepto], [VICE].

List of available lossless conversion methods:

* `aas2fcp` - `Advanced Art Studio` to `FacePainter` multicolour graphic converter.
* `aas2kla` - `Advanced Art Studio` to `KoalaPainter` multicolour graphic converter.
* `aas2png` - `Advanced Art Studio` to `PNG` multicolour graphic converter.
* `art2png` - `Art Studio` to `PNG` hires graphic converter.
* `fcp2aas` - `FacePainter` to `Advanced Art Studio` multicolour graphic converter.
* `fcp2kla` - `FacePainter` to `KoalaPainter` multicolour graphic converter.
* `fcp2png` - `FacePainter` to `PNG` multicolour graphic converter.
* `fli2png` - `FLI Designer` to `PNG` FLI graphic converter.
* `fun2png` - `Fun Painter` to `PNG` Interlaced FLI graphic converter.
* `gun2png` - `Gunpaint` to `PNG` Interlaced FLI graphic converter.
* `kla2aas` - `KoalaPainter` to `Advanced Art Studio` multicolour graphic converter.
* `kla2fcp` - `KoalaPainter` to `FacePainter` multicolour graphic converter.
* `kla2png` - `KoalaPainter` to `PNG` multicolour graphic converter.
* `png2aas` - `PNG` to `Advanced Art Studio` multicolour graphic converter.
* `png2art` - `PNG` to `Art Studio` hires graphic converter.
* `png2fcp` - `PNG` to `FacePainter` multicolour graphic converter.
* `png2kla` - `PNG` to `KoalaPainter` multicolour graphic converter.

## Version

Version 1.2.0 (2025-09-27)

## Prerequisites

Install build, test and runtime libraries:

    $ sudo dnf install boost-devel doctest-devel libpng

Install the latest version of [libcbmgfx] graphics library:

    $ sudo rpm -Uvh https://github.com/pawelkrol/libcbmgfx/releases/download/libcbmgfx-1.2.0/libcbmgfx-1.2.0-1.x86_64.rpm
    $ sudo rpm -Uvh https://github.com/pawelkrol/libcbmgfx/releases/download/libcbmgfx-1.2.0/libcbmgfx-devel-1.2.0-1.x86_64.rpm

Install packaging software (optional, if you want to build
an RPM package):

    $ sudo dnf install -y rpmdevtools rpmlint
    $ rpmdev-setuptree

## Installation

Clone the repository:

    $ git clone https://github.com/pawelkrol/cbmconvert.git

Compile and install the program:

    $ cd cbmconvert
    $ make -j16
    $ make check
    $ sudo make install

Uninstall binary files from the system:

    $ sudo make uninstall

Distribute software as an RPM package:

    $ make dist

Remove all compiled files:

    $ make distclean

Run the program:

    $ cbmconvert                                         \
        [--force]                                        \
        [--palette=<colodore|palette_6569r5|pepto|vice>] \
        <input-file.cbm>                                 \
        <output-file.png>

    $ cbmconvert                                         \
        [--background=<0..15>]                           \
        [--force]                                        \
        [--interpolate]                                  \
        [--palette=<colodore|palette_6569r5|pepto|vice>] \
        <input-file.png>                                 \
        <output-file.cbm>

An appropriate conversion method is automatically detected
based on the input and output file extensions.

## Copyright and Licence

Copyright (C) 2025 by Pawel Krol.

This software is distributed under the terms of the MIT
license. See [LICENSE] for more information.


[Advanced Art Studio]: https://csdb.dk/release/?id=171452
[Art Studio]: https://csdb.dk/release/?id=21048
[Colodore]: https://www.pepto.de/projects/colorvic
[Commodore 64]: https://en.wikipedia.org/wiki/Commodore_64
[FacePainter]: https://csdb.dk/release/?id=30873
[FLI Designer]: https://csdb.dk/release/?id=31592
[Fun Painter]: https://csdb.dk/release/?id=143804
[Gunpaint]: https://csdb.dk/release/?id=98240
[KoalaPainter]: https://csdb.dk/release/?id=67839
[LICENSE]: https://github.com/pawelkrol/cbmconvert/blob/master/LICENSE.md
[libcbmgfx]: https://github.com/pawelkrol/libcbmgfx
[PNG]: https://en.wikipedia.org/wiki/PNG
[Pepto]: https://www.pepto.de/projects/colorvic/2001
[VICE]: https://vice-emu.sourceforge.io
