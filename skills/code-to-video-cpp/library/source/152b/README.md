# Gond animal painting

A stag takes a step and lifts its head. Leaves in four colours open along its antlers, from the ears to the furthest twigs.

Trains of seeds and short strokes follow each form. The same marks change scale and direction as the animal turns into a tree in leaf.

## Reproduce study 606

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 134
    ./run.sh

Find the proof in `src/152/scratch/` and the silent six-second film in
`clips/152b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `b01fa3fc0d67131f33de861c85fb12d8ebe867698d509d1f536fc77c5b67823c`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/152/`, the program enters at `main.cpp:170`. Start editing at
`main.cpp:28`. main.cpp Grove::trunk, Grove::crown, Grove::shoot and Grove::seed

The frame of the skull moves the eyes and ears and anchors both antlers.

Follow each volume with an original family of painted marks and let two living forms share one outline.

Refit the body curves in trunk and place new growth points on the moving figure.

Pause with one ear against a branch. The marks on each should follow its own direction all the way to the overlap.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
