# Soft 3D app icon

An envelope flips open and a red notification pops out, bobbing into the corner of the blue tile.

A pictogram in soft satin relief performs a small trick on its own tile. One bright badge carries the whole change of state.

## Reproduce study 537

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 113
    ./run.sh

Find the proof in `src/135/scratch/` and the silent six-second film in
`clips/135a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `57353957d1f9588641f2938012e947d02038369150647ac813a5dcfe9ceddbad`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/135/`, the program enters at `main.cpp:126`. Start editing at
`main.cpp:45`. main.cpp Mail::panel, Mail::envelope, Mail::badge and Mail::shade

The board transform carries the relief, the hinge and the disc through one rocking motion.

Keep the soft panel edges, contrasting notification colour and three distinct shadow depths.

Replace the envelope panels with another recognisable app symbol and have its moving part release the disc.

Stop as the disc emerges. The near fold must hide its lower edge and the open lid must remain behind it. Check the numeral stays legible through the bank.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
