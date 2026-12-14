# Sculpted cartoon caricature

A man inflates his cheeks to blow out one birthday candle. It relights before his whiskers have settled.

Hard wedges over tiny eyes give way to ballooning cheeks. The moustache overshoots the face on each change of direction.

## Reproduce study 546

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 40
    ./run.sh

Find the proof in `src/137/scratch/` and the silent six-second film in
`clips/137b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `9539885fbd14371ce29c621001a6fa1595607e9f60fc6c17273ca88bd9555831`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/137/`, the program enters at `main.cpp:197`. Start editing at
`main.cpp:6`. main.cpp Birthday::face, Birthday::cake and Stage::material

craft.hpp frames the features in local coordinates and studio.hpp resolves the resulting meshes in depth.

Retain the tapered planes, moving cheek lobes, whole-head shear and delayed flexible tips.

Recast the party guest with a different physical effort and choose a small reversal to undo the huge gesture.

Check the hat against the moving skull in the smear and follow each pupil from the wick to the viewer.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
