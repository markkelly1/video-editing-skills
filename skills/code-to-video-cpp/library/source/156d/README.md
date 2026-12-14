# Isotype pictorial statistics

Seven birds perch above three. The two outside birds hop down in turn until both rails hold five.

Each small bird counts as one. A fixed pitch and unchanging scale let the viewer read a difference between rows by the number of occupied positions alone.

## Reproduce study 624

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 42
    ./run.sh

Find the proof in `src/156/scratch/` and the silent six-second film in
`clips/156d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `a4f1d38a28006e227d7d9a7b4de9610dca2f63482e7ea7a717b5e2438e906ca1`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/156/`, the program enters at `main.cpp:137`. Start editing at
`main.cpp:99`. main.cpp Event, Picture::perch, plumage, feather, bird and isotype with diffusion.hpp BedShadow

Event links the transfer path to the crouch and wing strokes while each instance uses the same sculpture and slot spacing.

Keep one repeatable object per unit, equal spacing, a fixed camera and a visible vacancy at every free position.

Choose another small object, assign it an action to cross the gap and set the initial and final illustrative counts in Picture.

Count ten birds at every stage. Their outlines should remain separate in flight, and the two rows should finish with five birds directly above five matching positions.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
