# High-key black-and-white photography

A little egret folds low over a silver pond and lifts clear of its reflection in a shower of droplets.

White feathers open against pale water and white sky. A black bill and two fine dark legs hold the silhouette together.

## Reproduce study 504

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 73
    ./run.sh

Find the proof in `src/126/scratch/` and the silent six-second film in
`clips/126d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `93a1f227dffbe99cc25ff8aff4a2ef83b4231e257187a4ed80f8d322d68b146a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/126/`, the program enters at `main.cpp:92`. Start editing at
`heron.hpp:12`. heron.hpp Bird::plume and Bird::torso, motion.hpp Bird::wing and Bird::leg, main.cpp Pond::aim and Pond::shade

film.hpp supplies projection and triangle depth, while Pond mirrors the same geometry into the ripples under the feet.

Keep the white lighting in Bird::white, the nearby depth test in Pond::shade and the equally bright background.

Replace the spine and limb poses in Bird::draw and adjust Pond::aim to leave enough room for the widest pose.

Watch the folded wing unfurl and check that neighbouring tips stay separate at the top of the stroke. If they vanish into the sky, lower the light on the underside.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
