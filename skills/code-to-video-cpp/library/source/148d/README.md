# Chibi anime

A tiny gardener heaves a daikon out of the earth, lands on her seat and holds up a smiling prize.

Put great weight in the head and almost none in the torso. Huge jewel eyes fold into a pair of brush curves on effort, impact and delight.

## Reproduce study 592

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 137
    ./run.sh

Find the proof in `src/148/scratch/` and the silent six-second film in
`clips/148d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `d7505cfd0b233fd6e15cb52ecd9e824f403d62a11117f74cf1df1516275ebbc0`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/148/`, the program enters at `main.cpp:282`. Start editing at
`main.cpp:57`. main.cpp moveGardener, head, limbs, sprout and patch

The garden, figure and loose soil share a depth buffer, a sun shadow map and a contour pass.

Keep the two-head scale, cheek-mounted eye surfaces, shut-eye curves and delayed head bounce.

Place the new contact object first, then solve the grips and toe positions around its release point.

Compare the planted boots with the seated soles after release. A floating torso, rigid fringe or unchanging stare would spoil the sense of weight.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
