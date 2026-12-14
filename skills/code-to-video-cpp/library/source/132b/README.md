# Engineering blueprint

A six-spoke flywheel drives a carriage between its end stops while a pointer traces the stroke against a fixed scale.

Opaque white construction profiles sit over a cobalt grid. Fainter dashed bores, dot-dash centre lines and fine dimension arrows distinguish geometry that can only be measured or inferred.

## Reproduce study 526

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 58
    ./run.sh

Find the proof in `src/132/scratch/` and the silent six-second film in
`clips/132b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `51166838c9e50ef3ec1a3235bfacab012ace6d2585d165faf45e80b8130ae786`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/132/`, the program enters at `main.cpp:244`. Start editing at
`main.cpp:9`. main.cpp Kinematics, Engine::construct, Draft::annotate and print with linework.hpp Drawing::trace and geometry.hpp Target::draw

One kinematic solution places the crank, rod, bearing sleeves, centre lines and moving scale pointer.

Keep the white line hierarchy, muted grid, true hidden arcs and dimensions laid out in model coordinates.

Redraw the machine parts and their linkage in Engine, then refit the arrows and centre marks in Draft to the new measured points.

Watch the pointer reverse at each end of the 260 mm scale. Each reversal should occur precisely as the two pins and the main shaft line up.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
