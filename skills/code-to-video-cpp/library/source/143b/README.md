# Long-lens aerial perspective

Two hot-air balloons drift past one another at dawn, briefly merging above a skein of geese.

A long lens brings far-apart subjects into the same patch of sky. Contrast falls away with distance until a succession of ridges dissolves into the light.

## Reproduce study 570

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 115
    ./run.sh

Find the proof in `src/143/scratch/` and the silent six-second film in
`clips/143b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `a8f5d41c50c8420ccbf3c6a9de0b652fd0c7e12ddb65e3ac8bf7240bab10d764`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/143/`, the program enters at `main.cpp:116`. Start editing at
`balloon.hpp:7`. main.cpp Dawn::light, mountains and migration set the depth layers. balloon.hpp Balloon::raise and fabric build and shade both craft.

All the silhouettes pass through the same perspective projection before range controls contrast and colour.

Keep a narrow field of view and make two subjects at different depths overlap completely.

Replace the balloons with other subjects of similar apparent size and redesign the receding landmarks.

Inspect the crossing one frame at a time. The distant basket must disappear along with the balloon, and the two sets of stripes must retain different black levels.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
