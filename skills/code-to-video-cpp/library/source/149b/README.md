# Newspaper comic strip

A hound blows a pink bubble in the first panel, nearly disappears behind it in the second and wears it in the third.

Keep the setup, escalation and punch line visible together. Let the earlier characters glance towards the last panel when its action overtakes theirs.

## Reproduce study 594

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 111
    ./run.sh

Find the proof in `src/149/scratch/` and the silent six-second film in
`clips/149b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `4dd5d28071acbcaf966971f7d0d651e81548b520a558447f5105e84b9b1834d7`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/149/`, the program enters at `main.cpp:157`. Start editing at
`main.cpp:82`. main.cpp gutter, pup, gum and Stage::material

One pup rig is posed three times on a common page with independent action clocks.

Retain the equal gutters, delayed action and held first two poses.

Choose a larger consequence for each repeat and give only the last performer the irreversible result.

Watch each gutter as the third bubble peaks. No pink should leak into the middle frame and all three stages of the joke should still read in the final image.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
