# Luxury watch photography

Light travels across a blue guilloché dial as the seconds hand advances and the exposed balance swings beneath it.

A narrow rake of light picks out minute repeated cuts in an enamel-blue surface. A second, cleaner reflection runs along the rounded precious metal edge.

## Reproduce study 613

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 83
    ./run.sh

Find the proof in `src/154/scratch/` and the silent six-second film in
`clips/154a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `c3876974dba84f0953271dc44cdcc0956cb39ee29a2b4e9cac56e881f8b19b16`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/154/`, the program enters at `main.cpp:132`. Start editing at
`case.hpp:61`. case.hpp Housing::make and escapement.hpp Movement::hands build the watch. main.cpp Atelier::engrave and Atelier::shoot light the dial.

The casing, exposed gears, hands and crystal share one camera and reflected studio panels.

Keep the grazing reflection, readable mechanism and precision contrast between grooves and bevels.

Replace the case, hands and ornament with a different machined instrument or small luxury object.

Inspect the aperture for actual rotation beyond the glint. The hand shadow must follow the key without obscuring the repeated engraving.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
