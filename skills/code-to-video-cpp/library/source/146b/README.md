# Anamorphic focus pull

A brass key swings across a ring of amber ovals. The ovals sharpen into the lights of a turning Ferris wheel.

A short slide and a single change of focus trade a ring of upright ovals for the spokes and cabins of a ride. One hard lamp leaves a fine horizontal blue streak.

## Reproduce study 582

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 28
    ./run.sh

Find the proof in `src/146/scratch/` and the silent six-second film in
`clips/146b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `fbb3c5c8789cccca8143d513d1d58a739aee086086b7704fe6ff928112cadc35`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/146/`, the program enters at `main.cpp:91`. Start editing at
`main.cpp:63`. main.cpp Lens::ellipse, Lens::stop and Lens::shoot, key.hpp Key::cast and midway.hpp Pier::ride

film.hpp provides the shared camera projection, geometry, linear colour buffers and final film response.

Keep the near and far objects separated in depth and give the far object a pattern of small exposed lights.

Replace Key::cast or Pier::ride and update the measured focus distances and flare source in Lens::shoot.

Pause halfway through the pull. Both depths should be soft, with vertical ovals on the ride, the chain still translucent at its edges and the flare level with its lamp.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
