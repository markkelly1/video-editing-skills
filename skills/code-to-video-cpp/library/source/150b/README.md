# Memphis Milano

At noon the pink doors of a clock cabinet open. A yellow cuckoo rides out on a blue shelf and calls twice.

A clock balances on splayed red legs and a ball foot. Crooked black marks follow the printed laminate while larger black and white stripes turn through the arch.

## Reproduce study 598

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 94
    ./run.sh

Find the proof in `src/150/scratch/` and the silent six-second film in
`clips/150b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `b85839f5a1e06713b78b27e61bbebec3dfe6ef4cd2af3cb9d92388afc6ecdb64`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/150/`, the program enters at `main.cpp:217`. Start editing at
`main.cpp:20`. main.cpp uses Furniture::cabinet for the assembly, Furniture::arch for the doors, Furniture::bird for the mechanism and Catalogue::squiggles for the printed finish.

The physical joinery in space.hpp feeds a pair of shadow views using light.hpp.

Keep one asymmetric construction, two different scales of pattern and broad unprinted colour.

Replace the clock and doors with a new piece of furniture and animate one useful fitting.

Shrink the view until the bird disappears. The asymmetric supports, graphic laminate, arch and wedge should still identify the style.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
