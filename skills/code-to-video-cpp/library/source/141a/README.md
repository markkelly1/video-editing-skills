# Micro-CT slice stack

A scan reaches the centre of a chambered shell and its brightest section swings out of the stack.

Grey sections accumulate into a translucent volume. A bright cutting plane travels from the outer wall to the spiral centre and turns face on to expose the chambers.

## Reproduce study 561

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 95
    ./run.sh

Find the proof in `src/141/scratch/` and the silent six-second film in
`clips/141a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `bb759b9ca74b0c7ea52f4b4009401d81327faac7532c2c1213be1216d7ed8d2f`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/141/`, the program enters at `main.cpp:115`. Start editing at
`main.cpp:7`. main.cpp Shell::section, Scanner::scan and frame with science.hpp Lens::project and Film::diffuse

Each dim plate and the moving cut sample the same specimen coordinates and pass through a common orthographic lens.

Keep the depth-ordered tomograms, the bright moving section and its turn away from the residual stack.

Replace the coiled wall and its septa with another density field, then place the final plane at its most revealing cross section.

Follow one chamber wall from the moving edge into the extracted section. Adjacent grey cuts should show different widths and a smaller section as they recede.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
