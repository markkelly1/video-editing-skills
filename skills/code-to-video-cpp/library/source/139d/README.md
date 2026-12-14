# Knolling

Three pencils swing off a notebook, a set square trades corners with a tape roll and the scissors close the last gap.

Loose tools square up in groups. Three graphite points, a notebook edge and the ends of the handles all come close to one line.

## Reproduce study 556

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 139
    ./run.sh

Find the proof in `src/139/scratch/` and the silent six-second film in
`clips/139d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `7b88e2216b709f90c4f5fd87728cc6a851392c5b87bd33e34e8ad44eb7f04325`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/139/`, the program enters at `main.cpp:234`. Start editing at
`main.cpp:178`. main.cpp uses Desk::build, Desk::pencil and Desk::scissors with Light::shadow for the moving contacts.

Stage in studio.hpp projects the same rounded solids into the lens and the light camera.

Keep the overhead camera and the measured gutters between tools, including when two share a larger footprint.

Replace the objects in Desk::build and adjust their individual resting coordinates in settle or pairPose.

Follow the equal gaps between the pencils during their turn. If the tips cut across one another, rotate the spacing vector with the bundle.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
