# Mid-century limited animation

A jazz cat plucks four notes on an upright bass, leans into a fifth and knocks his shades down his nose.

Build a sharp silhouette from a triangular jacket, tiny ankles and two long diagonals. Hold most of it still while a hand, a tail or a single glance delivers the beat.

## Reproduce study 591

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 107
    ./run.sh

Find the proof in `src/148/scratch/` and the silent six-second film in
`clips/148c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `a03e70f8be10d549f05bdbb45daf577e499a8dfcb3362f93743c956f529b4245`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/148/`, the program enters at `main.cpp:215`. Start editing at
`main.cpp:51`. main.cpp jazz, room, cat, arm and bass

One list of note times drives the finger pull, recoil, head nod, tail and delayed reaction.

Keep the uneven distribution of movement, the tapered forms and the graphic light wedge.

Replace the instrument with a different prop that can carry most of the movement before a full-body accent.

Cover the tail and glasses during the last note. The finger should still pull one pale string clear of the others and the bass should stay balanced on its endpin.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
