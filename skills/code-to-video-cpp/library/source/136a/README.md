# Botanical cyanotype

A fern tip lifts in the light. The fronds blow away and a ripple of rinse water brings a white fern and its pale blue echo out of the paper.

Bare paper holds the pale branching forms of the specimen inside a brushy field of Prussian blue. A lifted tip leaves two different exposures.

## Reproduce study 541

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 140
    ./run.sh

Find the proof in `src/136/scratch/` and the silent six-second film in
`clips/136a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `59e27461702f23e4a7c2125a0f7dc684f100a144cc927e774994ae09ce998e2c`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/136/`, the program enters at `main.cpp:166`. Start editing at
`main.cpp:5`. main.cpp Specimen::fern, LightRecord::exposure and Blue::mount

The same cupped leaf surfaces supply the physical plant, the moving shadows and both contact exposures.

Use a real raised specimen, a stationary sheet and a moving rinse that reveals traces of the exposure.

Replace the fronds in fern with another branching specimen and move the tip that lifts during exposure.

At the tips look for pale doubling, then follow the stem to its base. The sharp white base should appear only once.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
