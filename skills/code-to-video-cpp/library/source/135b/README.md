# Frosted glass interface

A clear sliding lens samples three fruits, doubles back and clicks into place over a pair of cherries.

A clear lens travelling across a frosted pill brings each choice into focus. The lens casts a short shadow and the outer glass carries a longer one.

## Reproduce study 538

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 139
    ./run.sh

Find the proof in `src/135/scratch/` and the silent six-second film in
`clips/135b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `bafef88d86f37c96dd8580df7cc5509caf329ced9daada855f77359094ccb824`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/135/`, the program enters at `main.cpp:191`. Start editing at
`main.cpp:31`. main.cpp Selector::fruit, Selector::expose, Selector::compose and Selector::confirm

The same plate coordinates position the meshes, frosted tray, spring detent and travelling lens.

Retain the two optical paths, the changing magnification and the separation between the two shadows.

Replace the three bodies in fruit with another trio of distinctive silhouettes and fit each within the clear radius.

At the first pause the two stems should be clean through the window. During travel, details should vanish exactly behind the frosted rim.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
