# Early home-console 3D

A dock robot heaves a crate onto a floor switch, throws up its claws and watches the loading door open onto a blue bay.

Blocky polygons carry small, sharply sampled textures. As the camera swings, the corners step across a coarse grid and the tiled floor bends along the triangle diagonals.

## Reproduce study 602

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 37
    ./run.sh

Find the proof in `src/151/scratch/` and the silent six-second film in
`clips/151b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `b44e7332a129ed95b54b2abf18c430f3ebabd3cf2340a9b6f09f67f29150042c`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/151/`, the program enters at `main.cpp:231`. Start editing at
`main.cpp:221`. main.cpp Dock::robot, Dock::crate, Dock::yard and Dock::draw, console.hpp Console::face and Console::output

console.hpp handles clipping, vertex snapping, affine mapping and colour reduction on the triangle engine in film.hpp.

Keep broad textured surfaces near the camera, spare geometry at the joints and a fixed pixel grid for the entire shot.

Replace the cargo action in Dock::draw and choose a camera path that looks along at least one large textured plane.

Watch a single joint between floor tiles during the camera move. It should bend along the mesh diagonal while the robot holds the crate steadily, with no full-frame jumps in brightness.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
