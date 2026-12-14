# Pushed black-and-white 35 mm

A stick hits a wet snare. A crown of spray breaks into silver beads that hang in the stage light and fall back.

A hard lamp picks out a bead of water or a chrome edge against a deep, grainy black. The mid-tones climb steeply into those silver highlights.

## Reproduce study 571

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 60
    ./run.sh

Find the proof in `src/143/scratch/` and the silent six-second film in
`clips/143c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `3cb1a00b38a2bf45646b0002b9be51c005ea976b81d60a7802e8aa50f85dc3f3`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/143/`, the program enters at `stage.hpp:314`. Start editing at
`main.cpp:11`. main.cpp snare, striker, spray and Stage::run with the Stage renderer in stage.hpp and focus gather in gate.hpp

Stage resolves shadows, reflected light, focus and the exposure clock for the drum, the stick and the airborne water.

Keep one hard backlight, a short shadow toe and new clumps of density-dependent grain on each exposure.

Replace snare, striker and spray with an action that briefly throws fine highlights into the unlit part of the frame.

Step through the strike. The bead must meet the dipping skin and its shadow at once, and individual droplets should remain distinguishable from fresh grain in the following frames.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
