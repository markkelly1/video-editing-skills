# Colour ASCII art

A tabby swivels an ear, turns to meet your gaze, then gives you a slow blink and a questioning tilt.

Lines of amber type follow the curvature of a face. Dense capitals catch the light, punctuation holds the half tones and two emerald eyes break the colour rule.

## Reproduce study 533

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 117
    ./run.sh

Find the proof in `src/134/scratch/` and the silent six-second film in
`clips/134a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `c28253f6c08202d70c104bf9e66bdfad6a5327c7b66f20720cc12791349d6ac2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/134/`, the program enters at `main.cpp:302`. Start editing at
`main.cpp:133`. main.cpp skull, tabby, pinna, row, stamp and frame

The row sampler feeds the same depth-tested type printer for closed skull rings and folded ears.

Keep the hand-punched alphabet, the spacing by arc length and one contrasting colour reserved for the moving feature.

Replace skull, pinna and hair with the new subject’s surface and accents, then choose a single revealing turn in frame.

Freeze the turn halfway through. The letters must follow the bridge of the nose, and the far whiskers must emerge from behind the cheek without a gap.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
