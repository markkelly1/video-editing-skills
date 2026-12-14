# Neumorphic controls

A satin slider presses in and glides from moon to sun. The crescent sinks into the panel as the sun rises out of it.

Make every part from the same pale material. The only sign of a change of state is a reversal of relief, followed by a shift in the temperature of the light.

## Reproduce study 626

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 115
    ./run.sh

Find the proof in `src/157/scratch/` and the silent six-second film in
`clips/157b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `4a56b47bec78267f90e7286a24e4f0473b5002d624f8ec4c1513aa3f1db3a9eb`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/157/`, the program enters at `main.cpp:129`. Start editing at
`main.cpp:3`. main.cpp Switch::relief shapes the panel, Switch::puck revolves the moving top and Stage::material shades the paired lips.

The channel, disc, light temperature and icon heights share a single press and release curve.

Keep one material and the opposing light directions on convex and concave edges.

Replace the two distance fields with new symbols and offset the spring timing to match the travel.

Watch the sun as its centre passes through flush. The surface should disappear for a beat, then light on the opposite edge with no change of paint.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
