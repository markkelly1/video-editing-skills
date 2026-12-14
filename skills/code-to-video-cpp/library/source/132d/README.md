# Functionalist industrial design

An orange switch clicks across a portable radio, the carry handle rises and the tuning dial sweeps past a station before easing back.

A field of precise holes and a single graduated circle sit on one warm grey shell. Safety orange marks the switch and returns as a pinprick when power reaches the lamp.

## Reproduce study 528

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 91
    ./run.sh

Find the proof in `src/132/scratch/` and the silent six-second film in
`clips/132d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `c73327378fbcd3b6aa98829ee19e8d1a90898eb75c873aada441ecbc33d36a5e`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/132/`, the program enters at `main.cpp:249`. Start editing at
`main.cpp:147`. main.cpp Motion, Radio::shell, handle, tuning, grille and photograph with atelier.hpp Model::surface and Target::draw

A single control clock drives the switch, pilot, handle and dial while the lens follows the rising silhouette.

Keep a uniform corner family, low-gloss pale surfaces, one repeated functional detail and one coloured control.

Replace the tuning assembly and grille in Radio::build with the working surfaces of another appliance and retime its response in Motion.

Watch the grille during the camera arc. The felt behind each hole should remain dark as the lip catches the light, and the handle corners should rise together without a seam opening.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
