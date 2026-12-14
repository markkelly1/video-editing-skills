# Low-poly landscape

A white sail crosses a mountain lake as the stars fade, the snow turns coral and the water fills with turquoise light.

Large triangular planes carry a few decisive colours from the snow line down to the lake. Each plane holds a single shade while the light changes across the range.

## Reproduce study 601

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 71
    ./run.sh

Find the proof in `src/151/scratch/` and the silent six-second film in
`clips/151a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `6225960e627ddbaef99ac2b1e65b0b526a0b68681ea86bd0e8d5ca149d3886ce`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/151/`, the program enters at `main.cpp:249`. Start editing at
`main.cpp:113`. main.cpp Dawn::peaks, Dawn::boat, Dawn::view and Dawn::facetWater

film.hpp provides the camera and depth buffers used for the two views and the triangular lake surface.

Keep the broad flat planes, the narrow gap for the light and the same silhouettes in the reflection.

Move or replace the ridges in Dawn::peaks and choose one small moving form to set the scale and pace of the crossing.

Track the main summit in both halves of the shot. Its shape should stay recognisable in the moving water and its triangular faces should keep their boundaries through sunrise.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
