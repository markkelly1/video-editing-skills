# Editorial double exposure

A bear walks with a pine forest in its coat and tips its nose up as a flock escapes over its shoulder.

A landscape keeps its own horizon inside a walking animal. Echo the curve of its back with the ridges and let one element of the second exposure cross the outline.

## Reproduce study 621

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 124
    ./run.sh

Find the proof in `src/156/scratch/` and the silent six-second film in
`clips/156a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `537c6fb46f860ab69233ab4430ae834f5383677cbc2c193be7de9bc82effd88f`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/156/`, the program enters at `main.cpp:182`. Start editing at
`main.cpp:85`. main.cpp Bear::loft, paw and doubleExposure with forest.hpp Forest::stand and birds

Each lens renders its own depth and surface before the animal normals and the landscape material select the exposure.

Keep a broad moving silhouette, two independent lenses and one small crossing of the contour.

Replace the body sections in Bear and recompose the distant sun and flight path around the new shoulder line.

Watch the feet against the trees and follow the muzzle through the head lift. The forest must neither pitch with the head nor spill across the face. Only the birds should break free.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
