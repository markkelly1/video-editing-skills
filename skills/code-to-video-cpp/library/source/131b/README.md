# Didone fashion masthead

A length of crimson silk slips through the O of MODE as the four black capitals draw closer on ivory.

Vertical stress, very thin unbracketed serifs and upright black stems set the rhythm. One continuous red fold passes through a counter and across the baseline.

## Reproduce study 522

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 12
    ./run.sh

Find the proof in `src/131/scratch/` and the silent six-second film in
`clips/131b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `1fcba33551ff9fb2805ea6232e236d4d2a186495777ac5dfcbfe6df3c613b9a0`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/131/`, the program enters at `main.cpp:167`. Start editing at
`main.cpp:32`. In main.cpp, Matrices cuts and sets the capitals, Silk::weave builds the cloth and frame stages the pull. Studio::visibility in press.hpp casts soft shadows.

Studio rasterises the type and fabric into the same camera and light depth buffers.

Keep the vertical stress, the large difference between stem and hairline and a single fabric accent.

Cut new capitals in Matrices, then route Silk::spine through a generous counter or a space between stems.

Check that the silk passes behind the left stem of the O and in front of the right one. Can you still see the thin cross strokes and read all four capitals on a small tile?

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
