# Anthropomorphic feature comedy

A rabbit doorman tries to stand to attention until his ears launch his cap and catch it on the way down.

A formal coat stays almost perfectly still as two unruly ears launch and catch the hat.

## Reproduce study 547

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 68
    ./run.sh

Find the proof in `src/137/scratch/` and the silent six-second film in
`clips/137c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `2ef572159b2d1353223ab7f4d987d19cb104b44ef7ec45e925e57b200d02e88a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/137/`, the program enters at `main.cpp:222`. Start editing at
`main.cpp:6`. main.cpp Porter::ears, Porter::cap, Porter::head and Porter::uniform

craft.hpp gives the muzzle, eyes and clothing their own local frames and studio.hpp samples the moving meshes and shadows.

Give the species-specific gesture a physical consequence and let the tailored uniform retain its composure.

Swap the character, uniform and prop together, then solve the new contact points on the moving body.

Track both tips through lift and catch. The hat must separate visibly in flight, then settle on both tips as the head turns.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
