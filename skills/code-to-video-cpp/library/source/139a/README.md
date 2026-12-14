# Digital glitch

A spinning basketball glitches into ten coloured strips, slips through a metal grille and snaps back together for the next bounce.

Horizontal jumps in position and time break up a single moving object. Red and cyan edges leak into short runs of missing data as its parts slide apart.

## Reproduce study 553

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 58
    ./run.sh

Find the proof in `src/139/scratch/` and the silent six-second film in
`clips/139a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `3d24f6ddad350204cbe6eb0e658134fc880abb6fe38e460f24cdeea430cf2a99`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/139/`, the program enters at `main.cpp:218`. Start editing at
`main.cpp:27`. main.cpp Game::offset, Game::band, Game::paint, Game::fragments and Game::barrier

film.hpp supplies the perspective camera, triangle rasteriser and depth test for the court, solid sections and loose blocks.

Localise the fault to the moving body and tie each fragment's position to the gap it must clear.

Replace the sphere profile and panel markings in Game::band and Game::paint, then match the slice pitch to a new obstacle.

Inspect the ball on either side of the grille. A visible split in a black seam after the second bounce or any jump in a court marking gives the effect away.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
