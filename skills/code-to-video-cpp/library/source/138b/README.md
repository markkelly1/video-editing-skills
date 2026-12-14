# Painterly dramatic animation

An actor draws a grinning sun mask away from his face. He looks into its empty eyes and bows his head as a tear runs down his cheek.

Set one fixed expression against a fragile, changing one. Drag broad bands of pigment across both faces and let the spotlight catch a few sharp edges of silver, wet skin and gold.

## Reproduce study 550

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 90
    ./run.sh

Find the proof in `src/138/scratch/` and the silent six-second film in
`clips/138b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `e0228924d6bf1aa1e883cf47234bb4b05aa7fc1dc979f5125c8bd6a805d130cc`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/138/`, the program enters at `main.cpp:498`. Start editing at
`main.cpp:10`. main.cpp Actor::face and Actor::gilded sculpt the two expressions. Actor::glisten tracks the cheek and Stage::material breaks the light into painted strokes.

The studio.hpp mesh rasterizer resolves both surfaces in one depth buffer before lens.hpp gathers the narrow highlights.

Pair a rigid statement with a moving response and bind the brushwork to the volume of each face.

Reshape the prop and its openings around a new character, then time the reveal around a breath or a flinch.

Follow one eye through the opening as the two faces separate. The skin should give way to the curtain smoothly, and the paint should turn with the brow through the bow.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
