# Reduction linocut

Two more pulls of the same block turn an ochre impression into a lighthouse throwing a yellow beam across dark waves.

The printable surface shrinks as the image gains colour. A moon, a narrow beam and a line of surf survive because the block loses those areas before the darker passes.

## Reproduce study 576

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 130
    ./run.sh

Find the proof in `src/144/scratch/` and the silent six-second film in
`clips/144d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `6ef6cfe97275d2ea408e7e5797834f1aaad9518c990dc22c60a0de6b1adedb68`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/144/`, the program enters at `main.cpp:117`. Start editing at
`block.hpp:15`. In block.hpp, Plate::cut sets the design and carve cuts successive reliefs. In main.cpp, Bench::block swings the slab and sheet receives the registered colours.

The plate heights, mirrored face, roller colour and accumulated impression use one sequence of reductions.

Keep a single progressively reduced plate and transfer ink from each set of surviving crests into the same paper coordinates.

Change the scene in Plate::cut by assigning each area the number of the last ink it should receive.

Follow the moon on both sides of the hinge. Does the cut on the left preserve the yellow on the right, and do the white lighthouse and wave cuts stay clear through both pulls?

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
