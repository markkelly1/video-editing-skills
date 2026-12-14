# Reflections in a train window

As a train goes into a tunnel, an Alpine lake gives way to a sleeping tabby in the glass. Sunlight returns over a stone viaduct.

A lamp stays in the glass as a whole valley rushes through it. The passing tunnel wall makes a dim travelling companion visible.

## Reproduce study 505

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 51
    ./run.sh

Find the proof in `src/127/scratch/` and the silent six-second film in
`clips/127a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `de349aedada36ce0423f39974a818b765dc7dbf74ba0984c0833b01547035fb1`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/127/`, the program enters at `main.cpp:169`. Start editing at
`compartment.hpp:182`. lens.hpp Glass::reflected and mirror, main.cpp Journey::outside and Journey::expose, compartment.hpp Cabin::tabby and valley.hpp Valley::country

film.hpp handles camera projection and depth, while lens.hpp holds the dimensions of the window and the moving route.

Keep both mirrored cameras in Journey::expose and combine the reflected and transmitted light before printing.

Swap Cabin::tabby for a different subject beside the reading lamp and rebuild Valley::country for the passing view.

Follow the lamp chain through the mouth of the tunnel. It should stay with the carriage while individual trees and the dark edge rush through it at different speeds.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
