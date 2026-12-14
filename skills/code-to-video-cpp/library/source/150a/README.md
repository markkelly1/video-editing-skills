# Scandinavian interior design

A linen curtain billows beside a rocking chair. The wool fringe follows each swing as the chair settles.

A pale timber silhouette stands in a patch of window light. One dark woven accent connects the chair to the leaves across the room.

## Reproduce study 597

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 52
    ./run.sh

Find the proof in `src/150/scratch/` and the silent six-second film in
`clips/150a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `1824d7db0c6feeead59a6fa368f5b5b7491dfec994fcb1f88bd095c4ed72b439`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/150/`, the program enters at `main.cpp:239`. Start editing at
`main.cpp:51`. main.cpp uses Draft::chair to roll the runners, House::rocker to build the chair, House::blanket for the cloth and Day::expose for the window.

The joinery meshes in space.hpp use two light cameras through shadeDepth in light.hpp.

Keep the pale timber, open floor and one saturated textile or plant accent.

Replace the chair with another light timber piece and move the window patch to catch its joints.

Follow the lower edge of each runner. The contact point should move along the boards without the foot slipping, hovering or passing through the floor.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
