# Japanese minimalism

Two shoji screens slide apart to frame a maple. A red leaf settles on the tatami beside the tea bowl.

A dark timber grid divides the pale light. As the centre opens, the garden becomes the largest composition in the room.

## Reproduce study 596

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 92
    ./run.sh

Find the proof in `src/149/scratch/` and the silent six-second film in
`clips/149d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `e73b602d67cfc230644c62f3c79f3eefe56f11f5c93a15204371fb7f2f700e8d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/149/`, the program enters at `main.cpp:268`. Start editing at
`main.cpp:18`. main.cpp uses TeaRoom::screen and TeaRoom::garden for the two depths, Season for the travel and Wash::develop for the paper shadows.

Mesh in space.hpp and Stage in studio.hpp keep the screens and garden in one camera while a separate garden pass supplies the paper shadows.

Keep the low viewpoint, dark structural frame and one area of much stronger colour beyond the screens.

Change the garden, season and foreground vessel while preserving the empty span of floor.

Watch the opening and the bright patch on the floor together. Changing the gap should move the edges of the light along the mat.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
