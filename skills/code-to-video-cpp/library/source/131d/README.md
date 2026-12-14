# Hand-bent neon script

Warm light runs through the word Open. A turquoise underline catches a beat later and casts a second stroke across the polished counter.

A fine hot core sits inside a coloured glass rim. Cool reflections travel across the unlit lengths before the gas catches, then the same stroke appears in the glazed wall and polished counter.

## Reproduce study 524

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 110
    ./run.sh

Find the proof in `src/131/scratch/` and the silent six-second film in
`clips/131d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `e69f89540f2b72512654eb22e98474acf3d365ccf6925ae44d0acbb704adf6fc`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/131/`, the program enters at `main.cpp:257`. Start editing at
`main.cpp:62`. Circuit::open in main.cpp lays out the bends. Glass::cut in glass.hpp traces the tubes and Stage::shoot in main.cpp lights the wall, mirrors the runs and filters the glow.

The camera, wall reflection and counter reflection use the same capsule intersections and discharge levels.

Keep the tube radius constant, leave room for the returns and carry the same electrical cue into both reflective surfaces.

Redraw the centre lines in Circuit::open, place the glass crossings at different depths and set an ignition delay for each run.

Can you trace the separate tubes through the crossing in the O? Follow the turquoise stroke on the counter to check that the reflection follows its ignition and slips with the camera.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
