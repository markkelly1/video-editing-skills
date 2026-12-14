# Tidal land art

A wave rolls through a fish built from limestone on the beach. The lower stones vanish and a skeleton stands in the shallows.

Two arrangements of the same local material share a footprint. A natural change in water level makes the second one legible.

## Reproduce study 545

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 77
    ./run.sh

Find the proof in `src/137/scratch/` and the silent six-second film in
`clips/137a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f2b606edcc65fdde84d2d99a2bd1be865d4ef9d8ad1141eb36db620d2cfb60ff`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/137/`, the program enters at `main.cpp:171`. Start editing at
`main.cpp:49`. main.cpp Shore::installation, Shore::sea and Shore::tide

The dry beach and the submerged view share stone positions, light and depth.

Give the tide two distinct heights of stone to expose in the same design.

Redraw the spine and side pieces in installation and choose which ones should survive the wave.

Follow a low stone through the breaker. It should remain fixed to the sand and dim under water while its taller neighbour catches the sun.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
