# Preschool playdough animation

A blue elephant tosses a red ball from its trunk and catches it on its head as a little beret.

Build a toy from thumbed balls, thick rolls and pinched discs. Let a single bright lump change jobs through a press that a small child could imitate.

## Reproduce study 595

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 133
    ./run.sh

Find the proof in `src/149/scratch/` and the silent six-second film in
`clips/149c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `7f9fb4071b26568b95b50fa8618845e57186f6333c3c0924d75e51e210d87f8d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/149/`, the program enters at `main.cpp:159`. Start editing at
`main.cpp:56`. main.cpp pat, pose, elephant, cap and Stage::material

The trunk lip sets the starting contact and the head sets the moving landing surface and cap angle.

Keep one primary-colour lump, the pinched seams and the slow anticipation before a quick press.

Rebuild the animal from broad solids and let a new prop squash into another useful shape.

Cover the beret button and watch the red shape alone. It should keep its colour across release and press visibly into the crown before the eyes close.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
