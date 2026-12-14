# Lenticular 3D print

Tip the card and a red biplane flies out through a gold hoop. Tip it back and the plane retreats through the clouds.

Fine vertical lenses run across the face of a rigid card. The border turns as a single object while near and far details slide in opposite directions inside it.

## Reproduce study 604

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 69
    ./run.sh

Find the proof in `src/151/scratch/` and the silent six-second film in
`clips/151d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `ea0dc795d59690646e60b96afba2a21d56a58da05c4c6ec759e2ab92e4495475`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/151/`, the program enters at `main.cpp:90`. Start editing at
`flight.hpp:158`. main.cpp Postcard::plastic and Postcard::draw, flight.hpp Flight::draw and Flight::fuselage

film.hpp renders the angular view and main.cpp projects its striped surface onto a thick rounded card.

Keep the print border fixed to the plane of the card and use the viewing angle as the only input to the scene inside it.

Replace the biplane and hoop in Flight::draw with objects that clearly exchange depth as the card turns.

Compare two frames with the same tilt on opposite parts of the turn. The propeller and cloud positions should agree. Inspect the far edge for bands of moiré.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
