# Rotating polariser

A break in the reflected canopy reveals a red and white koi, then gold leaves fill the pond again.

The lens turns through a half circle. A reflected canopy thins to a veil and builds back up while a lily on the surface keeps its full colour.

## Reproduce study 581

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 46
    ./run.sh

Find the proof in `src/146/scratch/` and the silent six-second film in
`clips/146a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `519d73cb3f477cab3e4a798fbb8fe241650863e40c7b72237443abfcb7191dcc`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/146/`, the program enters at `main.cpp:68`. Start editing at
`pond.hpp:43`. main.cpp Analyser::expose and Analyser::gravel, pond.hpp Koi::fish, Garden::shore and Garden::surface

film.hpp projects submerged vertices through the surface and supplies the mirrored camera and colour buffers.

Keep a bright reflection above a darker subject and at least one unfiltered object on the waterline.

Replace Koi::fish and move the swimming shadow in Analyser::gravel to follow the new subject.

Watch the white petals, the fish and the sky at once. The petals should hold steady while the sky recedes unevenly across the ripples and the fish becomes easy to see.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
