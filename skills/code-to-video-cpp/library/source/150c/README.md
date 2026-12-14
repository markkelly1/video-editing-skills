# Googie roadside architecture

The EAT sign lights one letter at a time and a turquoise coupé follows the chasing bulbs to the diner.

A butterfly roof and raked supports turn the building itself into a roadside sign. The smaller fins on the approaching car pick up the same angle.

## Reproduce study 599

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 136
    ./run.sh

Find the proof in `src/150/scratch/` and the silent six-second film in
`clips/150c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `72f0dd843d1363dbc608ac61991f216b34ed712744b08f5dd3a406b5001ea3c4`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/150/`, the program enters at `main.cpp:358`. Start editing at
`main.cpp:72`. main.cpp uses Roadside::awning, Roadside::pylon and Roadside::coupe to stage the arrival, then Twilight::print exposes the lamps.

The mesh primitives in space.hpp give the architecture, lettering and car a common world scale and depth buffer.

Keep the uplifted roof, the leaning structural members and the separate vertical sign.

Redesign the roadside business, its lettering and the entering vehicle around a new roof profile.

Cover the neon sign. The high roof tips, diagonal props and window wall should still identify the period at a glance.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
