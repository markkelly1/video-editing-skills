# Searchlight in sea fog

A gull crosses a lighthouse beam and throws its shadow across the lit sails of a pitching cutter.

A moving cone of light reveals airborne moisture. A wing interrupts the beam and casts one shadow through both fog and canvas.

## Reproduce study 569

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 76
    ./run.sh

Find the proof in `src/143/scratch/` and the silent six-second film in
`clips/143a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `9337d2bdd29b38dda592913f1885a5500ceb8ddfb9c8181f75bbac7c783b4cf7`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/143/`, the program enters at `main.cpp:166`. Start editing at
`main.cpp:11`. main.cpp Flash::medium, Flash::shafts and Flash::paint share the cone. watch.hpp Cutter::rig and gull build the moving occluders.

The shadow map and the scene depth stop scattered light at the same geometry that receives the direct beam.

Keep the single beam moving across several depths, with a lit surface beyond the moving occluder.

Replace the sea, boat and gull with another hazy setting, a receiving surface and a crossing subject.

Follow a wing shadow along the beam to its landing place on the sail. If the air glows across the bird or through the hull, check the two occlusion tests.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
