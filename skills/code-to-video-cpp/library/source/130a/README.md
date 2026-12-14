# Sachplakat object poster

A red safety pin draws two fraying hems together, dips once and springs shut beneath its enamel hood.

One oversized product and one short word share a bare field of colour. A single cast shadow makes the object stand clear of the ink.

## Reproduce study 517

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 62
    ./run.sh

Find the proof in `src/130/scratch/` and the silent six-second film in
`clips/130a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `4c905e7f648c43e5a9dd73080b12528bd7a41bdff12d8d6392303da1c8e84c8d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/130/`, the program enters at `main.cpp:187`. Start editing at
`main.cpp:32`. main.cpp Pin::spring, Pin::guard, Pin::cloth and Pin::shade

The moving tangent of the spring sets the needle, the folded hems and their projected shadows.

Retain one enlarged product in action, a short heavy word and a hard shadow on a quiet ground.

Swap the coil and hood for the working parts of a new product, then reset the word and the colour field.

Follow the steel point as it rises. It should vanish behind the folded lip before the hems settle, while the word stays clear of both arms.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
