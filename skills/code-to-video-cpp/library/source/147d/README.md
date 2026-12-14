# Hard sunlight still life

A strip of shadow swings out from red sunglasses and opens into a second pair of dark, tinted lenses.

A low, hard key projects a second silhouette onto a field of yellow. The transparent lenses colour the light inside the sharp shadow of the frame.

## Reproduce study 588

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 113
    ./run.sh

Find the proof in `src/147/scratch/` and the silent six-second film in
`clips/147d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `e358b3e164c54ca19611d14aa2326054f14c135e3ddc965650a85097bce02f13`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/147/`, the program enters at `main.cpp:123`. Start editing at
`main.cpp:18`. main.cpp Summer::rim, Summer::eyelet, Summer::shadowing and Summer::material

The same product triangles generate the camera image, opaque shadow and coloured transmission map.

Keep a narrow source, saturated sweep and separate light transmission through coloured parts.

Replace the frame and lenses with another translucent product and adjust the supports until all contact points meet the sweep.

Look at each lower rim as the shadow turns. It should meet the rim on the table. The two coloured pools need to stay distinct from the surrounding dark projection.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
