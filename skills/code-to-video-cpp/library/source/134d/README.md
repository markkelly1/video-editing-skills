# Hidden-line wireframe

A mint-green wireframe teapot tips an amber stream into a waiting cup, then settles as the last ripples flatten.

Luminous mint meridians describe solid volumes against a near-black field. A second mesh in amber runs out of the spout and rises inside the cup.

## Reproduce study 536

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 89
    ./run.sh

Find the proof in `src/134/scratch/` and the silent six-second film in
`clips/134d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `bbe51e0f725d212933d1c0c8b924dd6bc2b39aefaf260bba3bc99822b9dadc57`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/134/`, the program enters at `main.cpp:259`. Start editing at
`main.cpp:125`. main.cpp Film::tri, skin, sweep, teapot, vessel, pour and print

All solids and the falling stream use the same surface sampler, analytic stroke widths and depth buffer.

Keep the depth-tested coordinate lines, careful spacing at grazing angles, restrained bloom and contrasting moving mesh.

Replace teapot and vessel with new swept or revolved surfaces, then give the accent colour to one material moving between them.

Inspect the handle against the belly and the stream behind the near wall. Rear grids must disappear cleanly and no diagonal should cut across a quad.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
