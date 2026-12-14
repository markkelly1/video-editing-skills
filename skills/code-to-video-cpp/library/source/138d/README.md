# Synthwave

A violet coupé banks across a broken causeway, cuts across a striped sunset and lands in a spray of hot pink sparks.

A giant striped sun holds the horizon as violet triangles stream past, their colours flashing on the bevels of a low wedge.

## Reproduce study 552

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 4
    ./run.sh

Find the proof in `src/138/scratch/` and the silent six-second film in
`clips/138d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 16. Its SHA-256 is `cacfe410d5f427fcf53cfc52b7eb195c468ddfdb5f5df3a33b636bfe2a1a85d5`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/138/`, the program enters at `main.cpp:174`. Start editing at
`speed.hpp:196`. main.cpp Causeway::draw, Causeway::sky and Causeway::tarmac with Coupe::skin and Drive::trackHeight in speed.hpp

film.hpp resolves occlusion and glow while speed.hpp keeps the road profile and the vehicle on one clock.

Keep the low chase perspective, the slatted sunset and the fading grid projected onto real terrain.

Replace the vehicle in Coupe::draw and use Drive::trackHeight at the new front and rear supports to recover its pitch.

Step through takeoff and landing. The far edge needs enough height to hide the road below it, while the camera must keep both groups of tail lamps in view.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
