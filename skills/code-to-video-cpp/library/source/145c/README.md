# Historiated initial

A dragon leans over the gold lip of its D and spits a star into the margin. The star opens into a scarlet rose.

A miniature story lives inside the first capital of the word. Gilded relief catches the light as the action spills over the ruled page and into the floral margin.

## Reproduce study 579

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 134
    ./run.sh

Find the proof in `src/145/scratch/` and the silent six-second film in
`clips/145c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `a26ff2cb0856440bad89d22b48036cc72178ebd74bf129623ebd95d77cd03ee1`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/145/`, the program enters at `main.cpp:291`. Start editing at
`main.cpp:45`. In main.cpp, Leaf::initial builds the letter, beast articulates the dragon and garden follows the star. Atelier::sweep and paint in atelier.hpp form and gild the relief.

The miniature, its gilded setting and the botanical ornament share a depth buffer, a shadow map and a moving reflection on the leaf.

Keep the illustration inside the opening of a real letter, with one gesture crossing its gold boundary.

Rebuild the initial and the remaining strokes of the word together, then stage a new miniature story within its counter.

At tile size, can you read the large D as the first letter of Draco? Follow the star from mouth to stem and inspect the wing tips against the patterned ground.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
