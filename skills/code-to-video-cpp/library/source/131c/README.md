# Y2K liquid chrome lettering

A drop of silver pulls free from the f in fizz, bounces into place above the i and sends a ripple through both z’s.

Round italic strokes carry a dark horizon between broad white softboxes. Pink and blue kicks bend back through the joins as the letters turn.

## Reproduce study 523

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 123
    ./run.sh

Find the proof in `src/131/scratch/` and the silent six-second film in
`clips/131c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `9751d99b9bb9a7c6b9ae0d1cb81985b3ca7b72f416213091f0a6930e85689943`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/131/`, the program enters at `main.cpp:249`. Start editing at
`main.cpp:56`. In main.cpp, Alloy builds the strokes, sdf welds them, studio sets the cards and expose filters the specular peaks.

The distance field supplies the silhouette, normal and secondary hits for the moving alloy.

Keep a broad dark reflection across the middle of each swollen stroke and a bright kicker low on the curve.

Draw new strokes in Alloy, choose a detachable detail and move the glint targets to the new joints.

Can you see air between the hook and the dot after the bounce? Check each narrow gap at thumbnail size and make sure the star glints ride the silver.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
