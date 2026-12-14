# Luminous elemental animation

A cloud misses a drooping flower with its first drop, squeezes out a shower and finds its own blush lit by the bloom.

A cloud folds into a squint as its cool core brightens. The flower below opens and warms the cloud from underneath.

## Reproduce study 548

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 122
    ./run.sh

Find the proof in `src/137/scratch/` and the silent six-second film in
`clips/137d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `d180a75693bf94161fc9ae7e7de82241e53546b299d7a7d83d18078c2ce6b98b`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/137/`, the program enters at `main.cpp:240`. Start editing at
`main.cpp:6`. main.cpp Mist::build, Mist::scatter, expression and blossom

studio.hpp resolves the solid surfaces first so Mist::scatter can terminate each view ray against the matching depth.

Keep the illuminated density field, the face registered within it and the returning light from the subject below.

Swap the vapour profile, the released material and the response of its companion together.

Trace the mouth through the squeeze and release. Check that individual drops leave the moving cloud before falling independently.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
