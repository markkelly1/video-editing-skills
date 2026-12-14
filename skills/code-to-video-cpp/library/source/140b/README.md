# Split-screen match cut

A ping-pong ball bounces off a bat, springs off a boxing glove and lands sunny-side up.

Three sets share the same horizon. A single yellow ball crosses both joins and changes its meaning when it lands.

## Reproduce study 558

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 62
    ./run.sh

Find the proof in `src/140/scratch/` and the silent six-second film in
`clips/140b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `b38fd8cb154de080d0fa8348fa017eeb0c2580471d94ada768cd446280b06d67`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/140/`, the program enters at `main.cpp:228`. Start editing at
`main.cpp:6`. main.cpp uses Beat for the shared flight, Prop::build for each stage and reel for the three-camera print.

The three cameras use the same mesh renderer in studio.hpp and meet on one supersampled strip.

Keep the shared height, continuous flight and one colour reserved for the passing object.

Swap the three props and choose a new visual rhyme for the landing.

Step through both joins and the glove compression. The moving circle must stay whole and sit against the glove at the lowest point.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
