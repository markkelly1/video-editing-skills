# American Tonalism

A lone rower crosses a violet marsh at dusk. Two strokes break the reflected treeline and leave gold rings behind the boat.

Umbers and violets draw distant banks into the same soft air. One narrow passage of warm light and its broken reflection carry the eye.

## Reproduce study 543

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 76
    ./run.sh

Find the proof in `src/136/scratch/` and the silent six-second film in
`clips/136c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f351c049ed6663cd68af5ac1abe016b023d9b686d4f65fa49515d2e49c410d64`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/136/`, the program enters at `main.cpp:241`. Start editing at
`main.cpp:50`. main.cpp Marsh::land, Marsh::punt, Marsh::water and Marsh::make

One scene supplies both the direct view and the upside-down geometry disturbed by the oar.

Retain the compressed values, softly lost distances and a small warm accent crossing a cooler field.

Replace the boat in punt and redistribute the enclosing trees around the new line of travel.

Look away from the boat and follow a trunk to the water. Its reflection should begin directly under it and briefly lose its edges as a ring crosses.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
