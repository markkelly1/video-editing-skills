# Grey clay render

A chameleon swivels its eyes, reels in a fly and takes a careful step along its twig.

One matte grey material covers every part of the sculpture. Soft light rakes across the relief and drops into the openings between the toes, eyelids and individual scales.

## Reproduce study 603

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 56
    ./run.sh

Find the proof in `src/151/scratch/` and the silent six-second film in
`clips/151c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `9e4abe2a419e727067adda8428f710ee294fa31f3297521cd560c1fbbd5c1ec8`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/151/`, the program enters at `main.cpp:229`. Start editing at
`main.cpp:224`. main.cpp Lizard::model, Lizard::prey and Lizard::grip, carve.hpp Carve::hide and studio.hpp Studio::develop

carve.hpp lofts the skin and sweeps tapered muscles while studio.hpp combines light-space shadows and local ambient occlusion.

Keep all surfaces on the same matte shader and build the identifying marks as physical relief.

Replace the anatomy in Lizard::model and use its joint positions to drive the skin, contact points and action together.

Step from frame 49 to 68. The tongue must emerge from inside the open jaws and stay connected on the return. Watch for scales slipping over the shoulder as the foreleg lifts.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
