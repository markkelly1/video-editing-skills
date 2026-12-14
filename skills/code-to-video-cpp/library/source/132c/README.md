# Isometric architectural cutaway

A red car drives onto a turntable, rises a storey on a scissor lift and slips through a striped barrier.

An open corner exposes two working levels at once. Mint architecture and striped yellow machinery frame the single vermilion object that passes between them.

## Reproduce study 527

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 103
    ./run.sh

Find the proof in `src/132/scratch/` and the silent six-second film in
`clips/132c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `20941e463618722cd992a867ac2f94de602c6205a64983b784fcb71fb7436f4c`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/132/`, the program enters at `main.cpp:272`. Start editing at
`main.cpp:219`. main.cpp Garage::construct, turntable, access and picture with atelier.hpp Lens and Target

The wheel contacts, scissor links, rotor markings and barrier take their phase from the same frame clock.

Keep the equal-axis view, the sectioned slab edges and one saturated payload moving through both levels.

Replace the approach road, rotating lift and roof garden with the two ends of a different transfer, then set the travel and clearances in construct.

Follow one yellow marking on the turntable. It should turn with the car while the square platform keeps its alignment and the wheels stay on the disc.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
