# Black-on-black rim lighting

Two headphone cups swivel in turn as the band opens, drawing a silver line around the cushions.

A thin cool reflection sweeps over piano black shells. A softer broken edge picks out the padded leather against the same black field.

## Reproduce study 507

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 138
    ./run.sh

Find the proof in `src/127/scratch/` and the silent six-second film in
`clips/127c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `562ede145fa6ee237b98a989f1e8a0fe5d96d17697981e641a5c2fdebf83ef8a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/127/`, the program enters at `main.cpp:193`. Start editing at
`main.cpp:42`. main.cpp builds Product::arch and Product::can, then Light::shade places each reflection.

Stage in studio.hpp interpolates normals for the strip reflections and resolves nine depth samples per pixel.

Preserve the different reflection widths for soft and hard surfaces and expose for the glint across the most convex edge.

Rebuild the arch and shells in Product, and move the pivot and local surface coordinates together in Rig.

At the front view, check that both ear pads stay distinct from the void. Pull the strip wider if a cushion disappears, and compress its peak if the hinge goes white.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
