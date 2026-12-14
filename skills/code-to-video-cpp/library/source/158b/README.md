# Liquid motion graphics

Two orange drops merge, stretch a thread between them and leave a tiny third drop hanging in the gap.

Use one uninterrupted glossy surface against an empty pale field. Let two large curves stretch a thin neck and give that neck a small shape of its own.

## Reproduce study 630

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 87
    ./run.sh

Find the proof in `src/158/scratch/` and the silent six-second film in
`clips/158b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `d633dd9da0742697e73fc800fc08acf5fe47d78a45c95d16348df46ed0a7d299`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/158/`, the program enters at `main.cpp:135`. Start editing at
`main.cpp:9`. main.cpp Surface::area joins the sections. Surface solves their total volume and Glass::draw intersects the fluid before Glass::shade places the studio reflection.

The same implicit envelope supplies the ray intersections, the pressure integral and the surface normals.

Use one shared volume constraint for every lobe and let the two ends of the bridge release on different frames.

Adjust the centre paths, the neck thickness and the free oscillation to suggest another liquid.

Step through the break in single frames. Both ends of the thread should narrow before parting, and the new bead should take its volume from the two outer drops.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
