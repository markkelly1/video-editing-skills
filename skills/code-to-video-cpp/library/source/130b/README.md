# Groomed fur in feature animation

A red panda cub watches a snowflake settle on its nose, sneezes it away and breaks into a grin.

The eye travels first. A searching look moves the brow, then the ears, while the pale guard hairs on the moving silhouette catch the last sun.

## Reproduce study 518

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 66
    ./run.sh

Find the proof in `src/130/scratch/` and the silent six-second film in
`clips/130b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `a6b248e3ec1cadc6175eacc680095ee9ed8a5dd2e75db30684dcb7cdfaa8aeb2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/130/`, the program enters at `main.cpp:480`. Start editing at
`main.cpp:8`. main.cpp Cub::pose, Cub::groom, crystal, paint and shot. The subpixel fibre rasteriser is Stage::hair in lens.hpp.

The lens projects the sculpt and each curved fibre through the same depth buffer before defocus and halation.

Retain a single attention point for both eyes and strand roots fixed in the undeformed skin.

Replace Cub::skull, the markings in Cub::face and the comb directions together when changing species.

Step through the blink and sneeze. The eyelids should meet on the globe, the snowflake should stay on the nose until release and the roots must travel with the skull.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
