# Early ray-traced CGI

A gold pendulum strikes a row of chrome balls and sends a ruby glass ball swinging over its own inverted chequerboard.

Polished primitives mirror a bright square lamp and a tiled floor. The glass turns the same grid upside down against a strip of blue sky.

## Reproduce study 551

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 6
    ./run.sh

Find the proof in `src/138/scratch/` and the silent six-second film in
`clips/138c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `2403e8445bc2b3dc522d32d8c7da4e405a3aaf1d7bb9f88fedf086584053772d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/138/`, the program enters at `main.cpp:54`. Start editing at
`main.cpp:13`. main.cpp Cradle::swing and Cradle::arrange with Trace::trace in ray.hpp

film.hpp supplies camera rays and exposure accumulation while ray.hpp handles exact intersections and shading.

Keep the nested reflections, short glass chord calculation and filtered black and white checks in ray.hpp.

Replace the pendulums in Cradle::arrange and move the floor caustic in Trace::trace to follow the new glass object.

Pause at frame 23. All five spheres must meet. Advance a frame and verify that only the glass end has moved away and its red shadow has followed.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
