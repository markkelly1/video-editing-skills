# Colour Field soak-stain

Blue runs along a fold in raw linen. The cloth tilts back and a warm yellow wash opens a green inlet in the blue.

A large interval of bare cloth divides two expanses of colour. Their overlap makes a third field with a soft, irregular edge.

## Reproduce study 515

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 132
    ./run.sh

Find the proof in `src/129/scratch/` and the silent six-second film in
`clips/129c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `c57ade82395d6e1aae0b0541c6a78af5714d9c0483383d714c85f597d84d9298`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/129/`, the program enters at `main.cpp:125`. Start editing at
`main.cpp:21`. main.cpp Stain::support, Stain::advance and Stain::tint

The same changing height field drives the pigment transfers and the surface that catches the light.

Retain the slow change of slope, transparent overlap and a generous margin of unpainted cloth.

Redraw the starting pools in reservoirs, then place the trough so that the two colours meet off centre.

Follow the blue fringe through the return tilt. If it travels back intact, increase absorption into the fibres so the first pass leaves a visible stain.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
