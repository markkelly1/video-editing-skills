# Inflatable typography

A crumpled red U and P fill with air. The P floats up, pulls the thread tight and lifts the U after it.

Two sheets of glossy red film swell from a shared outline. Broad white reflections replace the small, broken ones as pressure smooths the faces. A fine lip remains around every curve.

## Reproduce study 625

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 119
    ./run.sh

Find the proof in `src/157/scratch/` and the silent six-second film in
`clips/157a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `f259f8dfbf2f128e2310c8d34c76cd5216265ab6cc84135cdbb22ffde91fa997`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/157/`, the program enters at `main.cpp:64`. Start editing at
`skins.hpp:17`. skins.hpp Skin::channel, point, attach and Balloons::tether with main.cpp lacquer and floatUp

Each skin finds its own lowest point before the fixed thread length determines when the second letter must leave the ground.

Keep the paired skins, narrow welded outline, pressure-dependent wrinkles and a reflected studio panel.

Replace the letter skeletons in Skin::channel, open up tight counters and put the eyelets on opposing edges of the new forms.

Track the lower curve of the U as the P takes off. The U must stay grounded until the thread straightens, with no stretch afterward. Watch the opening of the P for pinching.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
