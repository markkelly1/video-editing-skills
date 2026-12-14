# Vertigo dolly zoom

An astronaut turns to watch a ringed planet swell across the sky as the camera retreats along a narrow deck.

A figure holds the same size while the foreground folds inward and a far object grows until it fills the sky.

## Reproduce study 583

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 61
    ./run.sh

Find the proof in `src/146/scratch/` and the silent six-second film in
`clips/146c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `6c9bf020a9bec398f72ba6db642f1018b1a60dd9edadefa62ba931b5b666e96d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/146/`, the program enters at `main.cpp:77`. Start editing at
`main.cpp:50`. main.cpp Shot::expose and Catwalk::rail, eva.hpp Walker::suit and orbit.hpp GasGiant::colour

film.hpp rasterises each articulated pose twice, once as a projected deck shadow and once in the main view.

Keep the figure close to the reference plane for the zoom calculation and add visible markers between that plane and the camera.

Replace Walker::suit and GasGiant::colour, then adjust lens scale to match the height of the new subject.

Compare the height of the suit at both ends. More railing posts should enter beside the same boots while the distant rings grow more than fourfold.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
