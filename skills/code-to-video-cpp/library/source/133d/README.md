# Gothic stop-motion puppetry

A monocled toymaker winds a box until a tiny skull in a matching top hat springs out and sets his own teeth chattering.

Pair an impossibly long silhouette with an exact little mechanical joke. Stage both in a skewed miniature room and hold the main puppet on twos while springs, teeth and flame move on ones.

## Reproduce study 532

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 67
    ./run.sh

Find the proof in `src/133/scratch/` and the silent six-second film in
`clips/133d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `dce8c38c4115fa5afe7b6d94dff53dfbdb637dea82354ff291c52d1ff28d5bdb`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/133/`, the program enters at `main.cpp:114`. Start editing at
`clock.hpp:6`. clock.hpp action, stageBox and toy, maker.hpp eye, portrait and winder, main.cpp Stage::run

One performance clock drives the crank, two-link elbow, hinged box, rising spring and delayed facial response.

Retain the mismatched glass eyes, tactile cloth and the split exposure cadence between the puppet and its mechanism.

Give the puppet another trade and echo one of its most distinctive features on the object that surprises it.

Step through the hand leaving the crank. The fingertips must uncurl without stretching, the elbow must clear the desk and the toy must stay attached to the top coil through its overshoot.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
