# Two-tone graphic silhouettes

A cyclist sprints across a diagonal finish, turns from black to white and raises a fist.

A single diagonal reverses the rider, the three rotating spokes and the road. Slim gaps keep the closest limbs legible where one solid crosses another.

## Reproduce study 509

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 72
    ./run.sh

Find the proof in `src/128/scratch/` and the silent six-second film in
`clips/128a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `bf43c52db10182343536a1179dae2a5f1ebe4b2a16bf30467d691fe222bb523a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/128/`, the program enters at `main.cpp:263`. Start editing at
`main.cpp:115`. main.cpp uses Cycle::bicycle, Racer::build and print to resolve the two exposures.

Stage in studio.hpp records the nearest surface and its group for every projected sample.

Keep the diagonal in the plane of the action and apply each value reversal to both the ground and the model.

Replace Cycle and Racer with the new solids and assign the moving parts that need clearance to the foreground groups in Stage.

Check the hand crossing the helmet and the gaps between the spokes. If they disappear, separate the overlaps in depth or widen the openings before changing the palette.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
