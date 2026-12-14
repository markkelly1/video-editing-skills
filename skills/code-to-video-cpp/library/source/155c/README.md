# Schematic transit map

A barrier closes across the red line. A yellow marble changes to blue, rolls over the bridge and reaches the lighthouse.

A yellow passenger changes lines at one white ring. At the next crossing, a raised blue track carries it right over the red.

## Reproduce study 619

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 91
    ./run.sh

Find the proof in `src/155/scratch/` and the silent six-second film in
`clips/155c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `d064c26298d7069414b3329cd19a30fe12ae63aa5ee789567d553a195cd68db2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/155/`, the program enters at `main.cpp:216`. Start editing at
`main.cpp:68`. main.cpp Route::rail, Trip::turntable and Trip::travel

The bead and the enamel rails read the same cumulative distances along the route.

Keep station size independent of route length and give transfers a different profile from crossings.

Replace the stops with stages in a service and give one path a temporary interruption.

At the white ring the marble must depart on the other colour. At the bridge it should keep rolling on blue without pausing.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
