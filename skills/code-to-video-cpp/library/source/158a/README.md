# Wayfinding pictograms

A white traveller runs for the lift. The suitcase rolls inside, the doors slide shut and the yellow arrow turns upward.

Use a sign’s limited vocabulary to tell the whole story. Keep the figure, luggage and doorway white against blue, then spend one accent colour on the change of direction.

## Reproduce study 629

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 83
    ./run.sh

Find the proof in `src/158/scratch/` and the silent six-second film in
`clips/158a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `af37d87069dea19db623fd90646d15f316d75516e4b1fbe2a2ecf1a1a34dfcfe`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/158/`, the program enters at `main.cpp:144`. Start editing at
`main.cpp:4`. main.cpp Sign::slab gives the bars their shared profile, Sign::travel poses the traveller and Sign::direction turns the arrow.

The same rounded extrusion forms the sign, door leaves, limbs and arrow while depth sets their order.

Keep the head separate, limb widths consistent and the sign face square to the camera.

Replace the destination and the traveller’s prop, then time the arrow to the moment of arrival.

At thumbnail size, trace the wheel across the jamb. It must remain attached to the suitcase and be fully inside before the doors conceal it.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
