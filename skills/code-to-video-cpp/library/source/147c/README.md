# Cloud tank effects photography

A white thunderhead boils up over a mountain observatory, rolls over and spreads into a shelf as the dome closes.

A live volume of suspended dye becomes a towering thunderhead. A separately lit miniature in front of the plume fixes the apparent scale.

## Reproduce study 587

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 91
    ./run.sh

Find the proof in `src/147/scratch/` and the silent six-second film in
`clips/147c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `107ea7b46eb50add0420a302bc212c2f88e6ad185cae789a16aad9d74effc667`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/147/`, the program enters at `main.cpp:118`. Start editing at
`tank.hpp:25`. tank.hpp Tank::inject, Tank::step and Cloud::march, then main.cpp View::observatory and View::expose

The same packet positions drive the light attenuation volume and the inverted camera exposure.

Keep the inverted density transition, rolling jet and separate miniature depth.

Replace the dome and ridges with a different landmark and restage the nozzle centres around its silhouette.

Watch the first lobe fold over and spread. A smooth expanding oval means the flow has lost its rotation. No dye should cross the nearby dome.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
