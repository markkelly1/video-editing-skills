# Petzval portrait

A red fox pricks one ear, turns towards the lens and tilts its head inside a swirl of sunlit leaves.

The eyes stay sharp in a small central field. Round highlights just behind the head stretch into tangential crescents near the corners, making still trees seem to swirl.

## Reproduce study 585

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 95
    ./run.sh

Find the proof in `src/147/scratch/` and the silent six-second film in
`clips/147a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `cf69a890b95222fefc10071bb30f8cf58ee4217fced6aa81cd8ac07fb5c576aa`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/147/`, the program enters at `main.cpp:83`. Start editing at
`main.cpp:56`. main.cpp Petzval::pupil, Petzval::wood and Petzval::expose, coat.hpp Vixen::skull and face.hpp Vixen::features

film.hpp supplies the rasteriser, world camera, defocus buffers and colour response.

Keep the point of interest close to the optical axis with small luminous shapes at several depths behind it.

Replace the fox calls in Petzval::expose and adjust the eye height and distance to suit the new sitter.

Compare the central catchlights with a corner of the frame. The outer highlights should be narrow and tangential while the trunks behind them remain upright.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
