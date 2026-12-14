# Global flow map

Points of light converge on the Atlantic coast, cross the ocean in a single stream and fan out from a European hub.

Amber traffic rides raised great-circle arcs over a cool dotted globe. The line weight and spacing of moving lights carry the traffic pattern across the turning horizon.

## Reproduce study 564

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 111
    ./run.sh

Find the proof in `src/141/scratch/` and the silent six-second film in
`clips/141d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `628bb6ee3eb3c022d5565e4e8a733e7afaedc671396e8d451dde4dd38f5ffbf7`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/141/`, the program enters at `main.cpp:146`. Start editing at
`main.cpp:16`. main.cpp itinerary, Arc::along, planet, transmit and frame with coast.hpp Coast::area and ink3.hpp Studio::stroke

The coast mask, graticule, hub markers and path endpoints use one longitude and latitude convention.

Keep the shared spherical depth test and arc-length traversal with a contrasting head and tail.

Change itinerary to use a different origin, relay order or route weight and set the longitude of the camera path to follow the main transfer.

Follow the longest arc as its destination moves around the limb. The lit tip should keep travelling at a steady speed in space and disappear behind the globe whenever the route goes out of view.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
