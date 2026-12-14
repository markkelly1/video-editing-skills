# Isometric pixel art

A little steam launch rises in a canal lock. The striped gates swing apart, two lamps turn green and the launch steams through.

Two pixels across for every one down. Three-tone ramps and an ink-dark contour separate the working parts of a little cutaway world.

## Reproduce study 535

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 97
    ./run.sh

Find the proof in `src/134/scratch/` and the silent six-second film in
`clips/134c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `1bda91617f6794dbcbf1680c4a019d8c7ada5f53e3fe3931d5965527fba4ba36`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/134/`, the program enters at `main.cpp:366`. Start editing at
`main.cpp:101`. main.cpp Lock::eye, bank, water, cottage, gate, boat and frame

The same projected depth test orders the masonry, steam, paired gates, changing water surface and moving hull.

Keep the orthographic grid, three-colour ramps and crisp depth edges at a single native resolution.

Replace bank, cottage and boat with a different little working scene, then time its moving parts together in frame.

Follow the coping along both banks at full size. The diagonals must keep their two-to-one rhythm while the curved prow crosses between the gate leaves.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
