# Polish theatre poster

Five typewriter keys rise inside a painted mouth. The lips clamp down on CISZA, the Polish word for silence.

A single improbable object carries both the image and the lettering. Red brush marks, an almost solid black and the warm colour of the paper hold the whole picture together.

## Reproduce study 580

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 96
    ./run.sh

Find the proof in `src/145/scratch/` and the silent six-second film in
`clips/145d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `9557090a5c01a4c12222c134656dd4e2b5f0d177c126eae54e079b728f0fdf12`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/145/`, the program enters at `main.cpp:137`. Start editing at
`main.cpp:58`. In main.cpp, Mouth::lip forms the jaw, key builds the mechanisms and print stages the closure. Studio::sample in press.hpp transfers the brush grain to the print.

The jaw and the rotating keys share one depth test, one paper texture and a common progression from open to closed.

Keep the title on a physical part of the visual metaphor and use one strong painted colour.

Choose a new pair of objects with a shared action, recut the letters and make the final movement resolve the word as well as the image.

Cover the final two seconds. Can you tell what is springing up from the lower lip? Uncover the ending and check that the mouth closes without covering any letter.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
