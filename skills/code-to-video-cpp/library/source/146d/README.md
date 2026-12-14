# Rear-curtain flash

A single roller skate takes a bend, dragging two amber bands that catch up as it slows.

Two glowing wheels draw amber trails through blue shadow. At the leading edge a white flash picks out the eyelets and crossed laces.

## Reproduce study 584

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 79
    ./run.sh

Find the proof in `src/146/scratch/` and the silent six-second film in
`clips/146d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `cc243933d11e44433d8fcef2ca43fe36c80efafc13f14ff2fd13d59a7bf30306`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/146/`, the program enters at `main.cpp:70`. Start editing at
`suede.hpp:212`. main.cpp Flash::shutter and Flash::dolly, suede.hpp Skate::build, Skate::upper and Skate::wheel

film.hpp supplies the depth buffer, mirrored floor camera, blur and display transform.

Keep the flash on the final pose and the camera moving across the whole ambient exposure.

Replace Skate::build and its path, then measure the new speed for the sample spread and the floor contact shadows.

Follow a bright wheel hub through the bend. The continuous light should extend behind its sharp outline in a smooth band and shrink as it slows.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
