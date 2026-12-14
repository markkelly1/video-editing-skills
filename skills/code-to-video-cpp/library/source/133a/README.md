# Kinetic action anime

A fox-masked swordswoman springs from a lake, draws a blue crescent over the sunset and lands in a fan of spray.

Compress the body hard before takeoff, hold the airborne silhouette and spend the fastest drawings on one luminous sweep. Hair and silk describe the movement a beat later.

## Reproduce study 529

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 76
    ./run.sh

Find the proof in `src/133/scratch/` and the silent six-second film in
`clips/133a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `7fa01f25208178bc87efecff0463625db4fa4f11acaa7df237787b5ed34c9075`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/133/`, the program enters at `main.cpp:105`. Start editing at
`fox.hpp:7`. fox.hpp pose, blade and perform, water.hpp spray, main.cpp Stage::run

The same pose function drives the moving camera, living figure, blade history and reflected mesh.

Retain the compressed takeoff, suspended middle and fast streak built from a moving contact point.

Repose the wrists and ankles for another athlete, replace the sword with a new prop and put the distant silhouette in a contrasting hue.

Scrub through the top of the sweep and watch the leading edge meet the sword. Check the opposite end of the pose for a boot leaving the water before its splash.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
