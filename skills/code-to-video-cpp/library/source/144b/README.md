# Bleach bypass print

A steam engine vents beneath its cylinder, then the polished rods drive two red wheels up to speed.

Hard black recesses, glancing silver edges and a residue of oxide red. The moving surface reveals a little more colour whenever it leaves the reflection.

## Reproduce study 574

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 44
    ./run.sh

Find the proof in `src/144/scratch/` and the silent six-second film in
`clips/144b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `700b102f051078928ce50a2f5ae3f0c4e3a69508082d7de578bb6e154836e788`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/144/`, the program enters at `stage.hpp:314`. Start editing at
`machinery.hpp:79`. machinery.hpp wheel, drive and chassis with vent, Stage::material and Stage::run in main.cpp

The angular solution in drive positions both pins and the sliding crosshead while distanceTravelled carries the track past the lens.

Keep moving broad reflections over a single surviving paint colour, deep contact shade and a neutral silver density response.

Replace the running gear with another heavy mechanism and carry its one displacement clock through surfaces, shadows and surroundings.

Follow a single joint through both dead centres. Its bearing must stay concentric, the rod must retain its length and the silver edge should remain separate from the red spokes.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
