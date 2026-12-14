# Doppler velocity radar

A radar sweep catches two opposing winds curling around one eye and resolves them into green and red lobes.

A fan of luminous rays updates a dark range grid one bearing at a time. Inbound returns turn green and outbound returns turn red, exposing the two sides of a vortex.

## Reproduce study 562

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 112
    ./run.sh

Find the proof in `src/141/scratch/` and the silent six-second film in
`clips/141b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `2ee8d34db3690f52c143424ca90a148b6337314435019852fafa0a9b7a1aace5`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/141/`, the program enters at `main.cpp:142`. Start editing at
`main.cpp:15`. main.cpp Storm::echo, Radar::sweep, graticule and display with science.hpp Lens::at and Film::diffuse

A single antenna angle selects the sample time for every polar cell and positions the illuminated sweep.

Keep signed velocity, staggered sample times and perspective separation of the nested sweep cones.

Swap the vortex for a different three-dimensional flow and set the return strength from the local scattering medium.

Track a patch just behind the beam. Its velocity colour should hold until the next pass even while the lens moves, and the paired lobes should reverse sign across the core.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
