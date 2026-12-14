# Backlit beverage photography

Condensation runs down a citrus spritz while bubbles rise around turning ice.

The brightest light comes through the drink, revealing its colour and clarity. A cold rim of light separates the outside beads from the rising bubbles.

## Reproduce study 614

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 78
    ./run.sh

Find the proof in `src/154/scratch/` and the silent six-second film in
`clips/154b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `ca0a785d8fe2b923ec84ac1000a64ce3fd3ad0df30c26168a6c5a0cf117776b0`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/154/`, the program enters at `main.cpp:264`. Start editing at
`spritz.hpp:13`. spritz.hpp SurfaceDetail::dew, Soda::hit and Ice::hit supply the details. main.cpp Terrace::path and Terrace::shoot trace and expose the glass.

The camera rays test the outer beads and inner bubbles separately before the lens blurs the terrace.

Keep transmitted colour, legible glass edges and opposing motion inside and outside the vessel.

Change the glass proportions, absorption, garnish and character of the background light to suit a new drink.

Follow one drop as it crosses a bubble. The drop should distort the surface beneath it while the bubble stays behind the glass. Inspect the ice for flat white patches.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
