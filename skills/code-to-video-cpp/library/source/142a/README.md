# Spectral waterfall

A trombone slide extends and returns, bending a whole ridge of harmonics behind it.

A bright orange frequency trace leaves a violet wake. The pitch bends once in the newest row and that bend travels backwards through a three-dimensional field of harmonics.

## Reproduce study 565

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 67
    ./run.sh

Find the proof in `src/142/scratch/` and the silent six-second film in
`clips/142a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `8f2db4ccb7f87f6b42136b8921f1c421a0d1ffb15213dbb4003854057b7e1990`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/142/`, the program enters at `main.cpp:141`. Start editing at
`analysis.hpp:7`. analysis.hpp extension and Spectra::fft with main.cpp Ensemble::spectrum, trombone and frame

The slide extension determines both the visible brass geometry and the instantaneous frequency that feeds the silent spectral analysis.

Preserve the shared timing between the source gesture and the sample windows, with the newest spectrum facing the viewer.

Replace the slide motion and synthetic waveform with another periodic mechanism and its matching signal, then refit the range of bins.

Track the first two peaks on the nearest edge. Both should move towards lower frequencies when the slide extends, with the second moving twice as far as the first.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
