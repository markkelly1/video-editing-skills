# White architectural model photography

Nine white roof blades fold back to reveal a spiral stair, then spread out and close over the court.

The whole building sits on the exposed edge of a layered board. Card thickness, a fine handrail and the tree crowns establish its scale before the mechanism moves.

## Reproduce study 600

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 31
    ./run.sh

Find the proof in `src/150/scratch/` and the silent six-second film in
`clips/150d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `92474c2c9be660ba70c1a76a145cb8138c8ac25152d3a0e3f5212156b3b7eb41`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/150/`, the program enters at `main.cpp:252`. Start editing at
`main.cpp:15`. main.cpp uses StudioModel::base, StudioModel::louvre and StudioModel::tree for the model and Print::photograph for lighting and selective focus.

The model uses the same solids from space.hpp in the lens and in all three shadow views from light.hpp.

Keep the board in shot, repeat the same white stock and reserve a clear opening for one working detail.

Replace the gallery and stair with a new building, then make one canopy or wall operable.

Check both end views for the nearest corner of the base. The pencil-thin rails, visible sheet edges and tree shadows should survive even when the roofs are at their brightest.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
