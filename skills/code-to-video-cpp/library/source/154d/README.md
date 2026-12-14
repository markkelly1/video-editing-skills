# Negative-space logo reveal

Two midnight-blue wings bank away from each other, swing back and leave a white lightning bolt between their tips.

The symbol appears in the last sliver of white ground between two blue castings.

## Reproduce study 616

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 114
    ./run.sh

Find the proof in `src/154/scratch/` and the silent six-second film in
`clips/154d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `2932aae4b3a3c4139b527a60dbf350a63ed9a3ca7bbf66b8359c1ae67ed3135b`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/154/`, the program enters at `main.cpp:156`. Start editing at
`main.cpp:13`. main.cpp Outline::vane, Outline::cast and Identity::flight

The triangulated face and every bevel ring use the same outline vertices throughout the turn.

Keep two solid castings, a common viewing axis and a shared final edge alignment.

Replace the bolt with the outline of a keyhole and shape both vanes around the new gap.

Inspect the point at the bottom. It must taper almost to a hairline and stay open to the white wall behind it.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
