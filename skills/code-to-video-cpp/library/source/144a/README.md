# Tungsten-balanced colour negative

A bakery shutter rises at blue hour. Two trays of bread and croissants slide out into the light.

Street light goes deep blue around an amber shop interior. Bulbs keep hot white centres with a thin copper fringe, while the bread holds its crust colour.

## Reproduce study 573

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 117
    ./run.sh

Find the proof in `src/144/scratch/` and the silent six-second film in
`clips/144a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `0b19c75d2cfe88af73dda8efa6b8728591d1c58dd8f4b34203d5b3c0773b1cef`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/144/`, the program enters at `stage.hpp:314`. Start editing at
`bakery.hpp:109`. bakery.hpp racks, front and lampShade with Stage::material and Stage::run in main.cpp

The opening function positions the blind and clips light travelling from each pendant to the exterior.

Keep the locked tungsten balance, moving boundary between light sources and small red spill around bare bulbs.

Replace the shopfront and trays with a different aperture revealing warm interior action to the blue street.

Compare the painted door and the golden trays at full opening. If the street warms with the whole frame or the bulb bloom erases the bread scores, check the lamp masking and shoulder.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
