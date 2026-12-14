# Tone-on-tone studio colour

A pink flamingo bows over its reflection, then lifts its bill as rings spread across the pink pool.

The bird, pool and backdrop share one pink scale. The sharp cast shadow crosses a curved rim while the softer reflection breaks into rings.

## Reproduce study 508

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 83
    ./run.sh

Find the proof in `src/127/scratch/` and the silent six-second film in
`clips/127d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `f17a9383c06180001dab3574f660bed97947946c1af9fe0804e40a4cd62222d8`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/127/`, the program enters at `main.cpp:277`. Start editing at
`main.cpp:48`. main.cpp uses Pose, Flamingo::model and Studio::colour with the shared rose ramp.

Stage in studio.hpp projects the same swept solids into the key, the reflected view and the main camera.

Keep the single value ramp, the cast shadow and the reflected pass separate, and reuse the same pose across both views.

Replace the bird in Flamingo::model and attach the ripple origins to the new points of contact in print.

Pause with the bill in the pool. It should meet its reflection exactly, and the wing should stay legible without needing a second hue.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
