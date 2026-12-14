# Lorenz strange attractor

A spark circles a copper spiral, swings wide across its waist and winds itself into a second spiral of blue light.

A single wandering orbit traces two luminous coils in space. The gaps between the turns tighten into fine bands, then open around a pair of dark eyes.

## Reproduce study 554

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 66
    ./run.sh

Find the proof in `src/139/scratch/` and the silent six-second film in
`clips/139b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `6fc1afdf6c9702c31d2ea26909fa34f4fb8ca0297e79ecbfdf04fa81a05a6cdf`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/139/`, the program enters at `main.cpp:141`. Start editing at
`main.cpp:4`. main.cpp State::next, Orbit::at, Strand::light, Butterfly::field and Butterfly::shuttle

film.hpp supplies the perspective lens and exposure buffers while Strand::light integrates fine glowing segments at subpixel widths.

Use one integrated curve for both the accumulated filaments and the moving light.

Replace State::flow and the initial state in Orbit, then choose a stretch of arc length that shows the new system changing direction.

Step through the crossover at frames 75 to 88. The tip must follow an existing filament, and the receding loops must move against the near ones as the camera turns.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
