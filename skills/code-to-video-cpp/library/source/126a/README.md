# Expressive feature animation

A swimmer looks down, loses her brave smile and closes her eyes for one deep breath before she grins.

The first smile stays in the lips. The second lifts both cheeks into the lower lids, carrying a pair of bright window reflections with it.

## Reproduce study 501

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 135
    ./run.sh

Find the proof in `src/126/scratch/` and the silent six-second film in
`clips/126a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 17. Its SHA-256 is `f6171cdedd83b33eff4184cb13d47964667ef49ee25e15f0b065dd53924cf7de`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/126/`, the program enters at `main.cpp:477`. Start editing at
`main.cpp:14`. main.cpp Player::skinMesh, Player::eyes, Player::torso and Stage::diffuse

studio.hpp rasterises posed meshes and their shadow map, then lens.hpp gathers defocused light after skin diffusion.

Preserve the shared lip and cheek deformation, the eye target ahead of the head and the separate corneal reflections.

Restage the look and the breath around a new discovery, then replace the pool hall, bathing cap and straps with a different setting and costume.

Compare both smiles at tile size. Check the pupil positions through the downward glance and inspect the eyelid seals, chin and neckline as the shoulders rise.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
