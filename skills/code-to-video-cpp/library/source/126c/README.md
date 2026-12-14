# Wet streets at night

A red tram sweeps its headlamp across a flooded crossing, then the signal turns green.

A headlamp pulls a broken column of gold through long streaks of red and turquoise on rain-blackened asphalt.

## Reproduce study 503

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 76
    ./run.sh

Find the proof in `src/126/scratch/` and the silent six-second film in
`clips/126c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `4c5d84fcf9df2a094e468716f9afb32114d17c2609b15dc480d307e1a8e6ecf2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/126/`, the program enters at `main.cpp:205`. Start editing at
`coach.hpp:46`. main.cpp Night::buildAsphalt, Night::road and Night::expose, with Car::render in coach.hpp and rainRipple in rain.hpp

film.hpp supplies the triangle rasteriser and buffers, city.hpp places lights and tracks, and blocks.hpp builds the surrounding street.

Keep the matched shutter samples in Night::expose and bind the moving source to the same body in both cameras.

Replace Car::render in coach.hpp, then move the source and contact patches in Night::road to match the new vehicle.

Follow the headlamp over the stripes. The glow should break over the paint and lengthen again in water, with the wheels still planted on the rails.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
