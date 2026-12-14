# Grisaille illusion painting

A butterfly alights on a stone swan. The panel turns nearly edge-on and the swan’s deep niche proves to be a painting.

A carved niche, a pale bird and their deep shadows all share a thin painted surface. A live visitor casts the one shadow that can leave the picture.

## Reproduce study 542

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 37
    ./run.sh

Find the proof in `src/136/scratch/` and the silent six-second film in
`clips/136b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `152c85fde26dda0dd2e8cb25a85a6f328a3ee33be75e48a58e1f3d76d468c790`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/136/`, the program enters at `main.cpp:200`. Start editing at
`main.cpp:9`. main.cpp Image::swan, Image::niche and Cabinet::mount

The first light pass creates the painted values while the second handles only the real panel and visitor.

Preserve a monochrome sculptural illusion, a visibly thin support and one small coloured object with an independent shadow.

Rebuild the apparent sculpture in swan, then change the landing coordinates on the panel to match its new silhouette.

Track the dark shape under the curved neck. It should stay fixed to the painted oval as the separate wing shadow passes over the rim and onto the curtain.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
