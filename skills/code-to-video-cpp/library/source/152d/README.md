# Tingatinga enamel painting

A crowned crane bows, lifts a foot and opens its wing. Its partner repeats the dance, then the two bills meet.

Spotted black birds stand in clear profile against a wide smooth band of colour. Glossy wing marks, crown tips and bright round eyes carry the movement.

## Reproduce study 608

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 109
    ./run.sh

Find the proof in `src/152/scratch/` and the silent six-second film in
`clips/152d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `e1e2a8b63195d4aa7b1b031299fb4a6de3f9a311de96126f0a49a17671082ab6`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/152/`, the program enters at `main.cpp:178`. Start editing at
`main.cpp:85`. main.cpp Cranes::bird, Cranes::flight and Cranes::paint

The same timing controls the weight shift, wing fan, responding bow and final touch.

Preserve the silhouette, the contrast of enamel against a blended ground and the repeated painted marks.

Replace the dancers in bird and define a new contact point between their gestures.

Watch the nearer wing through its lift. Its rings must turn with the feathers while the eye and the red throat stay visible.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
