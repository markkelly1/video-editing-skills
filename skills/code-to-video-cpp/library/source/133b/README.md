# Retro mecha anime

A rescue robot powers up on its launch tower, swings its folded wings out and climbs past the gantry on four blue jets.

Break a bold three-colour silhouette into mitred armour, black intake fields and tight chrome highlights. Interrupt a steady camera retreat with short hydraulic movements and a final bank.

## Reproduce study 530

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 36
    ./run.sh

Find the proof in `src/133/scratch/` and the silent six-second film in
`clips/133b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `a7a10015d92e6759f6b609db1872a1925398afd5be34dc45259335c81d4887e5`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/133/`, the program enters at `main.cpp:119`. Start editing at
`kite.hpp:207`. main.cpp plate and Stage::run, kite.hpp helm, airfoil and robot, bay.hpp scaffolds

The same parent transforms position the actuators, downturned nozzles and moving jets while the launch clock drives the gantry retreat.

Preserve the bevelled castings, stepped shadows, panel scale changes and staggered hydraulic stops.

Replace the helmet, shoulders and moving wing pack with a different machine and stage its first useful action against a scale reference.

Cover the jets during deployment. Each intake should still turn from its stowed angle to face forward and each engine should hang clear of its arm before ignition.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
