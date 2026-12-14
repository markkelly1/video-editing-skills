# Low-pressure sodium night

A cat watches passing headlights turn its amber perch into a scarlet postbox, then back again.

A narrow amber spectrum collapses every surface to one hue. A passing beam brings the paint colours back one strip at a time.

## Reproduce study 566

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 55
    ./run.sh

Find the proof in `src/142/scratch/` and the silent six-second film in
`clips/142b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `c7d4d8f21a54ebbfe979afc6fb536b539ff62a453c1852c0a0a50397a04bcb21`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/142/`, the program enters at `main.cpp:112`. Start editing at
`main.cpp:3`. main.cpp Sweep, shade and frame set the spectral response and moving light. night.hpp postbox and tabby.hpp Tabby::model stage the street.

Project the same street into the lamp, headlight, camera and wet reflection views before compositing.

Keep the two independent lighting passes and an object with a strong colour change under white light.

Replace the postbox and perched cat with another pair of stationary and responsive subjects.

Look at the leading edge of the white beam on the postbox. Amber and red should coexist on the same cylinder while the kerb and wall cast independent shadows.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
