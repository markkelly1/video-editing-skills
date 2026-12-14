# Levitating food photography

Six floating layers of a cheeseburger drop together in order. The cheddar drapes over the patty and the sesame bun bounces once.

A full sandwich hangs in the air in six distinct bands. The space between them closes from the bottom up.

## Reproduce study 618

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 41
    ./run.sh

Find the proof in `src/155/scratch/` and the silent six-second film in
`clips/155b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f5fc9beb13b915e824740a1274331d228d80f168e4e0dec2efc3ed175b69b431`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/155/`, the program enters at `main.cpp:252`. Start editing at
`main.cpp:24`. main.cpp Stack::bread, Stack::lettuce and Stack::cheddar

Both the camera and the ingredient frames use the same six landing times.

Keep the gaps independent and let every contact move the rest of the stack.

Replace the burger layers with the components of a dessert and adjust the thicknesses and order of contact.

Watch the two slices above the patty. Their outlines must stay separate until the cheese falls and its corners fold over the meat.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
