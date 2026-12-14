# Dappled daylight

Leaf shadows drift across a terracotta jug and a lone poppy nods into a pool of sun.

A pattern of leaves bends over a rounded jug, opens into a pool of light and softens on the plaster behind it. One stem moves with the same breeze.

## Reproduce study 589

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 91
    ./run.sh

Find the proof in `src/148/scratch/` and the silent six-second film in
`clips/148a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `c194811ccc81474eb4d5d82039cd97fc9fde870891c9d17bdfaeb3c435ae4d96`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/148/`, the program enters at `main.cpp:136`. Start editing at
`main.cpp:11`. canopy.hpp Canopy::develop and Canopy::light, then main.cpp Terrace::urn, Terrace::flower and Terrace::shade

The light coordinates link the branches, vessel, wall and tabletop while the same gust bends the flower.

Keep the breeze, cool shadow fill and changing penumbra from foreground to wall.

Replace the clay and flower with another broad form and a smaller responsive detail, then aim one opening in the canopy across them.

Follow one leaf shadow across the shoulder. It must change shape with the curved receiver and soften over the distant plaster. Keep the handle physically joined at both ends.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
