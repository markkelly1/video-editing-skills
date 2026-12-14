# Automotive strip lighting

The lamps of a scarlet coupé come to life as studio reflections travel from the bonnet to the rear haunch.

Moving strips of white light trace the curves of a stationary car. Long unbroken reflections describe the bonnet and doors before the camera reaches a low side view.

## Reproduce study 611

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 79
    ./run.sh

Find the proof in `src/153/scratch/` and the silent six-second film in
`clips/153c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `68e52830fc7a7287d94962c48001360be16f7b0d4ac775aec58955ab18c24536`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/153/`, the program enters at `main.cpp:138`. Start editing at
`curve.hpp:11`. curve.hpp Car::skin and Car::wheel, coachwork.hpp Coupe::build and main.cpp Booth::studio construct the car and its reflected light sources.

The main view and the reflected view use the same travelling panels and material response.

Keep long moving strip reflections, a restrained floor reflection and an immaculate dark studio.

Replace the body profiles, wheelbase and glazing with another vehicle and align the strips to its strongest contours.

Follow a bright line from the front wing to the tail. Check for breaks over smooth surfaces, especially where the doors turn into the rear quarter panels.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
