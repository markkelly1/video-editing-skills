# Aerial wildlife tracking

A scarlet macaw banks over the rainforest and glides between waterfalls above a turquoise gorge.

A wide lens flies beside the animal and slips behind it as a gorge opens below. Nearby treetops rush past while distant ridges shift slowly through haze.

## Reproduce study 615

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 141
    ./run.sh

Find the proof in `src/154/scratch/` and the silent six-second film in
`clips/154c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `8a67617e4944d5accdb840993da9e847d243db30ac9b9cf064b7873d17b702de`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/154/`, the program enters at `main.cpp:179`. Start editing at
`flight.hpp:34`. flight.hpp Macaw::route and Macaw::wing lead the movement. gorge.hpp Gorge::cataract builds the falls. main.cpp Pass::drift and Pass::shoot follow the bird.

The route sets the animal pose and camera trajectory while separate exposure samples resolve each layer of motion.

Keep a close wide camera, a clear subject and several distinct distances passing at different speeds.

Design a new route around landmarks, then time the animal’s gait or flight to the changes in terrain.

Compare a nearby branch with the far wall throughout the bank. Check that both wing tips clear the frame and the head stays sharp when the feathers blur.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
