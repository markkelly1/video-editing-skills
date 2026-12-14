# Japanese gyotaku fish printing

A damp sheet turns back over a sea bream, revealing a reversed impression from snout to forked tail. One brush dab completes the eye.

The object and its reversed imprint meet at a rolling crease. Broad fields of black ink break into the fine repeated grain of scales and rays.

## Reproduce study 516

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 44
    ./run.sh

Find the proof in `src/129/scratch/` and the silent six-second film in
`clips/129d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `50f3e7f1a4afc2fc3cba344db1a04ccabe6828dde1e10237385b6e63ae3f516c`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/129/`, the program enters at `main.cpp:267`. Start editing at
`main.cpp:21`. main.cpp model, deposit, Plate and Proof::drape

One depth and ink map supplies both the draped paper height and the pressure trace on its underside.

Preserve contact with a real textured relief, the reversed impression and one small detail completed by hand.

Replace the specimen in model and move the reserved brush mark to a new anatomical landmark.

Pause at the gill. The corresponding ridges should meet in reverse order across the fold, and dark ink must remain attached to the paper as it settles.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
