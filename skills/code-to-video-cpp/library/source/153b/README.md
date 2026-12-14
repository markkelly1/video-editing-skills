# Byzantine icon painting

A seraph uncovers its face, lifts its gaze and spreads six red wings as light passes over the gilding.

A solemn three-quarter face rises through bands of warm tempera. Lines of gold divide the vermilion feathers against a luminous, tooled ground.

## Reproduce study 610

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 137
    ./run.sh

Find the proof in `src/153/scratch/` and the silent six-second film in
`clips/153b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `73a3c91e48a8f68979ac7b220f6cb006b349c51b1ce669cf412ee7e3e6597760`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/153/`, the program enters at `main.cpp:204`. Start editing at
`main.cpp:29`. main.cpp Icon::face, Icon::wings and Icon::burnish

The same viewing angle reveals the figure’s modelling and the hand-tooled edge of the halo.

Preserve the elongated planes, dark underpainting and independent motion of light on leaf.

Pose the figure in face and replace the feather fans with the new subject’s layered garment or attribute.

Track the highlight through a wing opening. It should cross the gold and disappear behind opaque paint without bleaching the eye.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
