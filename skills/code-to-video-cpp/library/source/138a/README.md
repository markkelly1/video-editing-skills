# Mechanical pantomime

A dock crane lowers its hook below a duckling, carries it to the edge of the quay and answers its bow.

A rigid machine notices something by lifting its working end. The elbow leans in and the last small swing at the hook reveals how carefully it has stopped.

## Reproduce study 549

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 85
    ./run.sh

Find the proof in `src/138/scratch/` and the silent six-second film in
`clips/138a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `6a2de3c910f000f9df1129c0976b2f2f9eb2aaed432feaa0ae943d726fcc8322`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/138/`, the program enters at `main.cpp:204`. Start editing at
`main.cpp:6`. main.cpp Lift::machinery, Lift::chick, Lift::wharf and Stage::run

studio.hpp projects the moving machinery into both the shadow and camera buffers before lens.hpp resolves the water and skyline.

Preserve the pauses before taking a load, the fixed link lengths and the follow-through on the suspended end.

Replace the passenger and harbour with another delicate transfer, sizing the support to its new load.

Check the underside of the passenger through the lift. Follow its arc towards the lens as it clears the hook, then verify the weight reaches the deck.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
