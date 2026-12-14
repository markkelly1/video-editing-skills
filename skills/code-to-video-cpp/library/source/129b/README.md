# Pierced modernist sculpture

A pale stone loop turns past a bronze one until the setting sun shines through both openings.

The view through the hollow carries as much weight as the surrounding mass. Two changing rims finally enclose a single disk of light.

## Reproduce study 514

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 134
    ./run.sh

Find the proof in `src/129/scratch/` and the silent six-second film in
`clips/129b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f022abe15231edf1a40eac84e8a9175dbce22fe54f9e2653ee0ae2cdc88262f5`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/129/`, the program enters at `main.cpp:154`. Start editing at
`main.cpp:11`. main.cpp carve, Coast::sculpture and Coast::shade

The same rotating group supplies the visible meshes, the light pass and the moving pedestal shadows.

Keep unequal bores with thick, rounded returns and one small focus of light beyond both.

Replace the paired contours in carve and tune their depth separation and final line of sight.

Hide the sun and look for separate strips of sky inside both bores. If they close together too early, increase the separation along the viewing axis.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
