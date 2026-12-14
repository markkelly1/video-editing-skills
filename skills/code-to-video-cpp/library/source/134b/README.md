# One-bit ordered dithering

A lighthouse sweeps a row of puffins. Two duck in time and the third waits until the beam catches its face.

Every dot is ivory or midnight. An eight by eight threshold screen turns the rotating shaft of light into a procession of increasingly dense chequers.

## Reproduce study 534

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 40
    ./run.sh

Find the proof in `src/134/scratch/` and the silent six-second film in
`clips/134b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `4e6cecd995d82f9b85dd0483bce2ec36780a7dd09e3d135746f91fbb070e5e80`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/134/`, the program enters at `main.cpp:332`. Start editing at
`main.cpp:140`. main.cpp Beacon::fog, Picture::auk, tower, rock and frame

Beacon supplies a single cone for surface illumination, the mist integral and the reflection on the water.

Keep the fixed dot pitch, the two contrasting inks and a travelling light that draws a luminous shape in the air.

Replace the birds and tower with contrasting silhouettes, then stagger their responses along the new path of the light.

Step through the lit cheeks. Eyes should survive the brightest pass and the chequer pattern should stay still as the cone moves through it.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
