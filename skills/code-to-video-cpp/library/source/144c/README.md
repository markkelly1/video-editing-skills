# Super 8 daylight reversal

A striped beach ball bounces past a pier and slows just as a wash of turquoise water reaches it.

Dense red and yellow vinyl against a turquoise sea, with pearly whites that run quickly into the shoulder. The small gate wanders slightly as the operator follows the bounce.

## Reproduce study 575

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 31
    ./run.sh

Find the proof in `src/144/scratch/` and the silent six-second film in
`clips/144c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `4006ba588c6f3090d86081d7823f6407708ac361d3f2fb5bf723f9e5ac1661d5`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/144/`, the program enters at `stage.hpp:314`. Start editing at
`resort.hpp:17`. resort.hpp pose, beachBall and resort with Stage::compose, material and run in main.cpp

The same pose and swash functions drive the bounce, wet reflection, contact shade and camera target.

Keep the late camera correction, saturated daylight primaries, visible grain and slight registration wander.

Replace the ball and pier with a new outdoor action whose changing direction gives the operator something to follow.

Step through the first landing. Watch the gap between the ball and its shadow close, then check that the coloured seams stay on the vinyl through the rebound.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
