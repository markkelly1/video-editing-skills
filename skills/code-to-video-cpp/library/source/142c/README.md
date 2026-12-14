# Epic moonlit silhouette

A stag as tall as a hill lifts its antlers out of the firs, scattering birds as its breath catches the moonlight.

A single dark contour turns against a vast pale disc. Tiny windows and a startled flock put a familiar scale beneath the silhouette.

## Reproduce study 567

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 69
    ./run.sh

Find the proof in `src/142/scratch/` and the silent six-second film in
`clips/142c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `96e967b1a5b2861ba731a9767687bbd82eac69c6382ab4b860e0cc6cc268409f`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/142/`, the program enters at `main.cpp:112`. Start editing at
`stag.hpp:14`. stag.hpp Stag::model and Stag::antler, ridge.hpp ridgeLine and flock, main.cpp moon and fog.

The long lens places the hills, moving body and flock in one depth buffer before the fog softens their edges.

Keep an almost unlit subject over a luminous field and one point of familiar scale in front.

Replace the neck sweep and forked crown with the silhouette and delayed gesture of another creature.

Cover the windows and flock, then bring them back. If the stag looks ordinary in both views, separate the scales and lower the tree line.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
