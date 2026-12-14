# Sculptural encaustic painting

A hot iron passes over a winter orchard. A black crow emerges from the milky wax and fades again from the tail upwards as it cools.

Pigment hangs at different depths beneath a translucent skin. A pass of heat clears the image and leaves a smoother path through the raised marks as the wax cools.

## Reproduce study 577

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 66
    ./run.sh

Find the proof in `src/145/scratch/` and the silent six-second film in
`clips/145a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `250e664dc35e200242733ffd64e53114cc125f6a6d51f8d91493f41ee53062c8`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/145/`, the program enters at `main.cpp:106`. Start editing at
`wax.hpp:117`. In wax.hpp, Paint::orchard and rook lay down the pigments and relief. Encaustic::sole and painting in main.cpp move the iron and evaluate the wax surface.

The sole position drives the local heat, surface levelling, clear pigment and cooling delay.

Keep the deep subject, a milky layer that scatters its pigment and a separate relief surface for the highlights.

Replace the orchard and bird with a new light ground and a darker subject inside the sweep of the iron.

Does the tool change the actual surface as well as the colour? Compare the ridges just ahead of the sole with the smooth trail behind it and watch for the staggered return of the veil.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
