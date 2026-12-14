# Black ink stippling

A sleepy hedgehog noses a pear off balance and bristles when it rocks back.

Small black dots scatter across the lit skin and crowd into the turning edge. White paper shines between the quills.

## Reproduce study 511

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 78
    ./run.sh

Find the proof in `src/128/scratch/` and the silent six-second film in
`clips/128c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `32cdd9c4daa2a09ca755b8169b8dded808a7f288a09af0901b6d83ae395ef5ea`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/128/`, the program enters at `main.cpp:200`. Start editing at
`main.cpp:194`. main.cpp Plate::coat, Plate::pear and Plate::face with Engraving::print in nib.hpp

film.hpp resolves depth and the camera while nib.hpp samples the visible faces and lays ink onto white paper.

Preserve the triangle order from pose to pose so Engraving::print can reuse each mark’s rank and position.

Replace the subjects in Plate::draw and vary the local darkness at each vertex, keeping the brightest surfaces sparsely marked.

Freeze on the push. Look for paper between the dots on the pear and a single point of contact at the nose. Step forward and watch for dots slipping across the cheek.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
