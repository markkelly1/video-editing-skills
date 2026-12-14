# Bent wire portraiture

A woman turns and smiles. Her iron eyelids close, a red earring swings and her profile changes again in the shadow on the wall.

Open wire bends describe a face at several depths. The same curves cast a second portrait with a different view of the ear, brow and cheek.

## Reproduce study 544

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 46
    ./run.sh

Find the proof in `src/136/scratch/` and the silent six-second film in
`clips/136d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `b89def78c08abbfed901da506c64b009e4119f3f8d9c6f7885a251f6a2984fc7`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/136/`, the program enters at `main.cpp:137`. Start editing at
`main.cpp:29`. main.cpp Portrait::likeness, Portrait::coiffure and Portrait::jewellery

The same head transform drives the wires, the light projection and the acceleration at the earring hook.

Preserve the empty spaces, physical wire sections and separation between the face and its cast profile.

Redraw the forehead and jaw stations in likeness, then fit the finer returns around the new socket and ear.

Cover the wall shadow and watch the ear cross the hair coil. If they move as one line, increase their separation in depth and inspect both silhouettes again.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
