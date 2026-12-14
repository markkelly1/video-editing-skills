# Anime background painting

The shower passes and a gust fills two carp windsocks above the tiled roofs of a seaside town.

Set hard little notes of roof glaze and dark wire against a broad painted sky. Let one bend of cloth register the same wind as the whole valley.

## Reproduce study 593

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 103
    ./run.sh

Find the proof in `src/149/scratch/` and the silent six-second film in
`clips/149a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `16417dd77ea15a34cb1e5843ff1fa9c6633aabc1f4174efcac057ba42c50accf`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/149/`, the program enters at `main.cpp:83`. Start editing at
`carp.hpp:54`. main.cpp Stage::run, carp.hpp koinobori, summer.hpp cloudBank, terraces.hpp house and shower.hpp shower

One camera and depth map connect the moving cloth, painted town, distant water and transparent rain paths.

Keep the deep arrangement of crisply drawn near forms, a moving middle distance and softly broken cloud shadows.

Replace the coastal terraces and their wind signs with another inhabited place and choose a small object that catches the change in weather.

Watch the scale arcs through the deepest bend and the wires against the islands. Sliding paint, rain through a roof or a fixed gap between near and distant forms breaks the illusion.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
