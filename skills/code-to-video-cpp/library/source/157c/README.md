# Turned wooden toys

A beech duck rocks onto its bill and taps an acorn. The acorn spins on its tip as the duck rocks back to rest.

Let a few turned volumes and one spot of paint carry the character. Give the grain a direction through the solid and let the curved base dictate the movement.

## Reproduce study 627

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 54
    ./run.sh

Find the proof in `src/157/scratch/` and the silent six-second film in
`clips/157c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `121e43761421c71b5f14ec0ad743f5a634b3a78765e62536540333a58b96ea42`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/157/`, the program enters at `main.cpp:159`. Start editing at
`main.cpp:5`. main.cpp Rocker::lathe turns the wood, Rocker::body and Rocker::acorn set the two pivots, and timber samples the fibres.

One tilt angle drives the rocker’s displacement and orientation while each piece carries its own wood coordinates.

Preserve the rolling contact, local grain direction and different decay times for the two objects.

Carve a new animal from a few turned profiles and solve its reach against a new spinning prop.

Trace the curved foot against the floor. As the duck dips, its centre should advance by the radius times the angle, and the acorn should wait for the tap before spinning.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
