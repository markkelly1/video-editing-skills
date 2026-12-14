# Long-shadow graphics

As the light drops, a red chess pawn casts a long blue shadow. Five points open into a queen’s crown.

Tie a small, bright object to an oversized diagonal shadow. Reserve the strongest detail for the far end of that shadow, where an unexpected second image comes into focus.

## Reproduce study 628

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 126
    ./run.sh

Find the proof in `src/157/scratch/` and the silent six-second film in
`clips/157d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f6e9dcc27577f79090251df3c88f0483d2276776bee89c5755659f8a58f0d089`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/157/`, the program enters at `main.cpp:148`. Start editing at
`main.cpp:41`. main.cpp Slice builds paired sections of the casting volume. Projection::run clips the cells above the receiver and casts them at the animated sun angle.

The span unions drive the camera intersections and the sun projection of the same solid.

Keep one fixed cross axis for both silhouettes and a shadow ridge that meets the foot of the visible object.

Replace both radial profiles and size the terminal detail so it fits the first object’s transverse span.

Cover the red object at the last frame and count five distinct finials. Check that the dark shape remains joined to the foot as the angle of the light changes.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
