# Force-directed network

Two clusters pull their bridge apart, reconnect through a different pair of nodes and send an orange pulse across.

Two airy clusters on ivory move under the pull of their links. The bridge recoils when it breaks and the arriving pulse changes a whole community from grey to orange.

## Reproduce study 563

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 136
    ./run.sh

Find the proof in `src/141/scratch/` and the silent six-second film in
`clips/141c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `18c1c8311da00ecad4148c0f315b864f7ed7c73d36ee9c26b5804b23ef0a041a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/141/`, the program enters at `main.cpp:194`. Start editing at
`main.cpp:16`. main.cpp Network::topology, step and show with ink3.hpp Studio::stroke and sphere

The solver records a position for every vertex at every frame, and the same link list determines which way the signal can travel.

Keep repulsion, elastic links and signal timing derived from the connected graph.

Replace the community trees and their anchors in topology and step, then choose the event that changes connectivity.

Identify the orange endpoints as the first bridge breaks. They should drop out of the way, and the second crossing should use a different pair of vertices.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
