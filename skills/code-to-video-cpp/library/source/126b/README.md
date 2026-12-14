# Minimalist character animation

A pear-shaped creature bumps its crest on a low bar, bows its way under and springs back up with a look of delight.

A single satin silhouette carries an entire reaction. The soft tip follows the belly into a bump and curls forward into a deep bow.

## Reproduce study 502

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 3
    ./run.sh

Find the proof in `src/126/scratch/` and the silent six-second film in
`clips/126b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `3e42c052c8d7ce65326db7b7e2ededce5e24616ce79dc63248b7f5c65b1ced75`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/126/`, the program enters at `main.cpp:222`. Start editing at
`main.cpp:22`. main.cpp Drop::surface, Drop::sculpt, gate and Stage::material

studio.hpp projects and depth tests the curved meshes, while lens.hpp resolves the samples and rolls off bright highlights.

Retain one continuous volume, a responsive contact patch and the delayed curl at the top of the gesture.

Replace the bar with a different physical challenge, then update the contact surface and the pauses that precede each new attempt.

Cover the eyes and check that the first impact, second attempt and recovery read in silhouette. Inspect the tip against the rod at the bump and through the lower pass.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
