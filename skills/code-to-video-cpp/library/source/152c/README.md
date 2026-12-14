# İznik underglaze ceramics

Fifteen cobalt rosettes turn over in a wave. A single painted garden comes together as the last tile settles.

A sweeping serrated saz leaf gathers a loose spray of tulips and carnations. Fine dark contours separate cobalt, turquoise and raised red slip on a creamy white ground.

## Reproduce study 607

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 140
    ./run.sh

Find the proof in `src/152/scratch/` and the silent six-second film in
`clips/152c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `fe77c1fc31efc75e3a07d2b4bb767282b87a266a33d40b180281063f97b51210`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/152/`, the program enters at `main.cpp:243`. Start editing at
`main.cpp:117`. main.cpp Ground::bouquet, Ground::saz, Tiles::kiln and Tiles::shade

One field of deposited colour and relief feeds the geometry and glaze of all fifteen tiles.

Use an asymmetric sweep of pointed leaves and fine black contours around a restricted underglaze palette.

Recompose the main spray in bouquet and fit the other flowers around the new centre of gravity.

Follow the large blue leaf across the middle seam. The painted details should align while the glaze catches a separate reflection on each tile.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
