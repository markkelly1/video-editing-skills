# Variable-width kinetic typography

WIDE draws itself taller and tighter, then a ripple opens each letter until the word spans the blue field.

A heavy sans headline changes proportion from one end to the other. Three thin bands run around the dark edges and show the depth of the bend.

## Reproduce study 521

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 63
    ./run.sh

Find the proof in `src/131/scratch/` and the silent six-second film in
`clips/131a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `f4e2bd4f161acd7883fe533926e58b5a20d5e53b2183d5aea421455a8fa91d48`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/131/`, the program enters at `main.cpp:153`. Start editing at
`main.cpp:99`. In main.cpp, Slug sets the width curves, W, I, D and E cut the four solids, map bends them and render samples the shutter. Studio in press.hpp resolves depth.

The same bend and width table drive the front face, the inlaid returns and the projected shadow.

Keep stroke weight independent of width, generous counters and the delay from one capital to the next.

Replace the four letter builders and adjust the compact and open advances in Slug to fit the new word.

Can you still separate the I from its neighbours in the deepest bend? Follow the inner contour of the D to check that both the counter and the edge stripes survive the squeeze.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
