# Bright-field glass photography

A heavy tumbler rocks across its foot, each swing bringing the black outlines closer until the rim settles level.

A luminous diffuser fills the centre of a clear vessel while two black flags draw out its contour. The thick foot contains an inverted copy of the studio.

## Reproduce study 586

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 12
    ./run.sh

Find the proof in `src/147/scratch/` and the silent six-second film in
`clips/147b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `7653995855fcc8cee1cf4d7029380f00f6219e499577ad781e0e6d7e015db796`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/147/`, the program enters at `main.cpp:154`. Start editing at
`main.cpp:22`. main.cpp Vessel::intersect, Still::motion, Still::surround and Still::trace

The same local intersection routine drives the direct view, internal bounces and floor reflection.

Retain the closed optical thickness, the limited width of the white diffuser and the black side cards.

Replace the generating profile with another glass object and match the support radius to its foot.

The rim must enclose clear white at maximum tilt. As the tumbler settles, the dark edge and its faint reflection should meet at the point of contact.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
