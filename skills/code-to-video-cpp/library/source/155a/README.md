# Industrial design marker sketch

A cobalt cycling helmet turns towards profile. Its smoked visor lifts a fraction, sweeps down and clicks against its stops.

Black ellipses run past a cobalt shell while broad marker strokes break into white paper at its crown.

## Reproduce study 617

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 108
    ./run.sh

Find the proof in `src/155/scratch/` and the silent six-second film in
`clips/155a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `e19362f645b055107e2d38045679636d9c7035f12d9539919069330544e9951a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/155/`, the program enters at `main.cpp:184`. Start editing at
`main.cpp:17`. main.cpp Prototype::roof, Prototype::shield and Prototype::render

The hinge, inset disc, visor edges and compass marks turn about one axle.

Keep the loose construction guides and a small set of overlapping marker values that follow the surfaces.

Replace the helmet with a hinged product such as a pair of binoculars and centre the guides on the working joint.

Follow the front intake through the orbit. Each patch of marker grain must stay on the shell while the visor reflects the room.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
