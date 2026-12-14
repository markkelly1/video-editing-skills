# Single practical lighting

A chick shakes off its shell and turns to greet a glowing filament.

A visible source motivates each shadow, reflection and change of exposure. The face comes to life when it turns into the light.

## Reproduce study 568

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 66
    ./run.sh

Find the proof in `src/142/scratch/` and the silent six-second film in
`clips/142d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `ef2a1f159e2d57705fc378deec093d186e9b1a52cb9fd9d4afc7d1ca2ae05e32`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/142/`, the program enters at `main.cpp:84`. Start editing at
`nest.hpp:81`. nest.hpp Hatch::bird, Hatch::halves and tidelamp build the subjects. main.cpp tone and glass shade the scene inside draw.

The lamp position drives the perspective shadow map, falloff, catchlights and lens glow.

Keep the source in shot and let the subject carry its own shadow across the face.

Replace the hatchling and egg with a new subject whose gesture changes the amount of visible light.

Cover the lamp and follow the edge of the cap shadow on the chick. It should still be possible to point to the exact light position.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
