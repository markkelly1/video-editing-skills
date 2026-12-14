# Mesh gradient abstraction

A half-twist travels around a floating ribbon, drawing a peach fold through a pool of violet and back to the start.

One broad surface carries several merging pools of colour. A travelling twist brings the far side forward without a cut or a colour seam.

## Reproduce study 539

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 96
    ./run.sh

Find the proof in `src/135/scratch/` and the silent six-second film in
`clips/135c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 13. Its SHA-256 is `d58ac027615839e1eed6f3bdbe6c3a808b53a2b65ccaed7c24e7a8e89327d4d2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/135/`, the program enters at `main.cpp:102`. Start editing at
`main.cpp:23`. main.cpp Ribbon::section, Ribbon::point, Ribbon::tint and Ribbon::fold

The same parametric surface supplies the visible mesh, the occlusion patches and the framing correction.

Keep the continuous colour field, broad soft lighting and slight thickness on the edge.

Reshape the spine and adjust its width, bow and palette while preserving the reversal at the join.

Trace the peach through the violet overlap and across the loop boundary. A jump in hue at the join means the cross section reversed without its colour field.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
