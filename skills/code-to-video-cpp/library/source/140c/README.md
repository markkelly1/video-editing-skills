# Gatefold magazine cover

Two blue halves of a magazine jacket swing open and a dahlia blooms right across the masthead.

Two semicircular cuts frame the bud. As the jacket opens they become matching scallops at the outer edges and the flower outgrows the original aperture.

## Reproduce study 559

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 121
    ./run.sh

Find the proof in `src/140/scratch/` and the silent six-second film in
`clips/140c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `ebdcaa4cef36208d507cca5695d8e628d8f90ca0cc31f8f4bd58157d1dac07be`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/140/`, the program enters at `main.cpp:228`. Start editing at
`main.cpp:77`. main.cpp uses Scene::sheet, Paper::book and Paper::flower with Press::shade to follow the changing folds.

Stage in studio.hpp preserves paper coordinates, depth and surface normals through projection.

Keep the matching cut edges, the reverse print and the upper light projected through both openings.

Replace the dahlia in Paper::flower and redraw the printed identity in mast and smallPrint to suit the issue.

Inspect each half of the masthead as the flap turns almost edge on. If the printed line drifts or jumps near the notch, recover the paper coordinates before shading.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
