# Gold foil stationery

A brass stamp lifts and the foil curls away from a green card. A glint travels from the swallow’s forked tail to its beak.

The foil leaves a fine metallic impression in dark, textured stock. A moving bank of light passes along the gold while the paper holds its diffuse colour.

## Reproduce study 623

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 120
    ./run.sh

Find the proof in `src/156/scratch/` and the silent six-second film in
`clips/156c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `2802551d910330196817f318e041a5c23e9d5dc31bc9d0e3dafac5e42eed20eb`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/156/`, the program enters at `main.cpp:144`. Start editing at
`die.hpp:18`. die.hpp Swallow, Die::shape and Die::impression, main.cpp Press::head, Press::peel and metal, diffusion.hpp BedShadow

Die computes the signed edge distances once and clips each of the three meshes at the same crossing points.

Keep one engraving for the tool and both halves of the transfer, with brilliant reflection confined to the metal.

Replace the swallow with closed contours for a monogram or botanical emblem and size the brass plate to clear every extremity.

Watch the released film at the tip of the wing. Its opening should match the mark below, including the narrow channels, with a cast shadow that softens as the film lifts.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
