# Responsive modular layout

A three-car train runs into a square tile, pushing its neighbours aside as the route marker reaches the last stop.

Rounded compartments trade space across fixed gutters. Each miniature responds to its new proportions by revealing more scenery, changing arrangement or redrawing its route.

## Reproduce study 540

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 121
    ./run.sh

Find the proof in `src/135/scratch/` and the silent six-second film in
`clips/135d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `38120a7f350274a09f1b146a90dfa7122f734af18faa05cc0689bac65a987850`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/135/`, the program enters at `main.cpp:228`. Start editing at
`main.cpp:9`. main.cpp Journey::Journey, Journey::Alpine, Journey::itinerary and Journey::expose

The layout supplies each miniature with a moving centre, a width, a height and a matching rounded aperture.

Keep the constant gutter, shared shadow direction and individual sizing rules for each compartment.

Replace the arrival with another object that needs room, then decide which neighbours can shrink and which need to rearrange.

Freeze at maximum compression. The clock face should remain round, the sun rays and pin should clear their rims and all five gutters should match.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
