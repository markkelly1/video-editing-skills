# Hidden-line instruction drawing

Four red links swing a sewing box apart to reveal three spools, then the two lids lift in succession.

A heavy ink contour encloses white parts. Finer strokes stop at the first solid surface and a single spot red picks out the moving linkage.

## Reproduce study 525

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 52
    ./run.sh

Find the proof in `src/132/scratch/` and the silent six-second film in
`clips/132a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `94f19984ef608d5289df615daeac6c9a7e1e0f9efb933e59723ea3c55252befa`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/132/`, the program enters at `main.cpp:127`. Start editing at
`main.cpp:61`. main.cpp Cabinet::half, assemble and plate with linework.hpp Drawing::trace and geometry.hpp Target::draw

Every panel, fastener and red lever is depth tested together before the visible creases receive ink.

Keep the three pen weights, white unshaded surfaces and one spot colour for the assembly that moves.

Replace the cantilever hinges and drawer pans in Cabinet with the parts and rigid joints of another operation.

Follow each top rivet past the vertical. It must stay centred in the bar, with the rear rim and any concealed screws disappearing behind the rising drawer.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
