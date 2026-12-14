# Reflected infrared photography

A black sloop comes through white reeds, swings its boom across and slips behind the other bank.

Sunlit leaves and reed blades glow almost white against a black sky. Dark fabric and bark retain their texture, even when they share the same sunlight.

## Reproduce study 572

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 53
    ./run.sh

Find the proof in `src/143/scratch/` and the silent six-second film in
`clips/143d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `43d929da8027d3e8729d3c186bfaa2946df9ee073b518f31575183cad9faadb4`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/143/`, the program enters at `stage.hpp:314`. Start editing at
`main.cpp:5`. main.cpp sloop, shore, reeds, Stage::material and Stage::run with geometry in stage.hpp

The main view and mirrored entrance pupil use the same moving meshes, shadow map and near-infrared material response.

Retain the independent infrared response of foliage, fabric, water and sky under the same directional sun.

Substitute a new dark moving subject and adjust the nearer bank to reveal its silhouette against luminous vegetation.

Compare sunlit reeds with the dark cattail heads on the same stems. If both are white, the reflectance assignment has lost its material distinction.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
