# Editorial duotone

A chameleon turns one eye towards a fly, flicks out its tongue and swallows.

Violet shadows and acid yellow light describe the entire photograph. The middle values carry fine relief right through the striped skin.

## Reproduce study 557

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 73
    ./run.sh

Find the proof in `src/140/scratch/` and the silent six-second film in
`clips/140a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `845c010b0f3ef6f9bc75a6fcf117435f58243657f578493000f4d446f32c0e0d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/140/`, the program enters at `main.cpp:296`. Start editing at
`main.cpp:36`. main.cpp uses Pose::curve for the strike, Lizard::build for the meshes, portrait for illumination and duotone for the final ink mix.

The view camera and key light share the same mesh and depth renderer in studio.hpp.

Keep a single high-contrast subject and put both the stage and the subject through one continuous ink mix.

Change the anatomy, perch and behaviour, then adjust the two ink colours to retain detail in the darker half.

Look at the stripes in the half-light. The scales should still turn away in relief and the darkest shadows should contain only the violet ink.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
