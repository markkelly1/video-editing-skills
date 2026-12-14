# Folding carton mock-up

A printed carton folds around a bar of citrus soap. The tab tucks in and an orange slice meets across the corner.

A printed net closes around its contents and a split citrus slice becomes one image across two faces.

## Reproduce study 620

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 119
    ./run.sh

Find the proof in `src/155/scratch/` and the silent six-second film in
`clips/155d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `445556c79343426af2d51dc4b1d86bfb1e7aa721d623a5e25f59a8a84cb1aad3`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/155/`, the program enters at `main.cpp:236`. Start editing at
`main.cpp:126`. main.cpp Pack::carton, Pack::card and artwork

The same panel dimensions set the hinge positions, print registration and clearance for the closing tongue.

Keep the scores, board thickness and shared corner coordinates in the same folding chain.

Wrap the net around a small chocolate bar and replace the citrus slice with a cocoa pod spanning the lid and side.

Follow the rind across the right edge of the lid. Both segments should meet on closure and remain fixed to their own panels as the camera turns.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
