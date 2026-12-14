# Volumetric LED sculpture

A blue kingfisher dives through a sheet of lit dots, catches a gold fish and lifts it clear of two widening rings.

An entire wingbeat travels through stationary rows of round lights. The same bulbs can become a feather, a splash and a patch of dark water.

## Reproduce study 513

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 24
    ./run.sh

Find the proof in `src/129/scratch/` and the silent six-second film in
`clips/129a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `edeaa19dbf2e5ac32971b156bcfa2044ac836fae6e142633c1a49cc8d20630c2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/129/`, the program enters at `main.cpp:21`. Start editing at
`bird.hpp:207`. bird.hpp Piece::make and Flight with Lattice::excite and Gallery::display in lattice.hpp

lattice.hpp distributes light in three dimensions before film.hpp resolves the taking lens and bloom.

Keep the fixed lamp addresses, three shutter samples per frame and round lens highlights.

Replace the surfaces called by Piece::make and use Lattice::accent for small features that must stay bright between rows.

Step through the catch. Track one lamp near the waterline as its colour changes. The lamp must stay in its row and the fish must remain in the bill as the bird rises.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
