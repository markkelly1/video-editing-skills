# Romantic fairy-tale CGI

A princess offers a fingertip to a golden butterfly, smiles as it settles and raises her hand to send it on its way.

Carry the glow from a tiny visitor across satin, skin and the eyes. Let a long turn through the wrist and neck end in a delicate contact, then hold for the expression.

## Reproduce study 531

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 82
    ./run.sh

Find the proof in `src/133/scratch/` and the silent six-second film in
`clips/133c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `102346b37a07916aa917e84788b678570e2db8d8bce70a0fe866539fce40a925`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/133/`, the program enters at `main.cpp:115`. Start editing at
`dancer.hpp:17`. dancer.hpp pose, Portrait::eye, hand and butterfly, main.cpp Stage::material and Stage::run

The fingertip drives the flight path, eye direction, emissive bounce and the trail of suspended motes.

Preserve the common gaze and contact target, the travelling light and the delay between the hand settling and the smile.

Replace the butterfly with another small source of light and shape a new folded costume around the gesture.

Cover the sparks and trace the last fingertip through the dip. The glowing body must ride the same arc and both pupils must follow it as it lifts.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
