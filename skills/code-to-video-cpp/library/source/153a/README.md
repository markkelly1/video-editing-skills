# Ayacucho retablo

Painted doors swing open on a dancer, a drummer and a string player. Two alpacas nod above them as the dancer sends her skirt spinning.

A pair of flowered shutters frames a crowded little world in two registers. Bright bands of colour recur on the shelf edges, the skirts and the animals’ blankets.

## Reproduce study 609

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 126
    ./run.sh

Find the proof in `src/153/scratch/` and the silent six-second film in
`clips/153a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `2f5757df7e802bfa2e73e77a8684500256c7280b2ceb1cec0c45f61a029efacd`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/153/`, the program enters at `main.cpp:330`. Start editing at
`main.cpp:71`. main.cpp Festival::casework, Festival::alpaca and Festival::dance

The lower stage, upper shelf and hinge pins share a fixed wooden frame that catches moving shadows.

Keep the floral painted doors, the intimate scale of the figures and the two simultaneous scenes.

Replace the cast in dance and musician, then let the upper register respond to the new action.

Watch a painted flower as the door passes edge-on. Its reverse should give way to a different flower while the hinge stays fixed.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
