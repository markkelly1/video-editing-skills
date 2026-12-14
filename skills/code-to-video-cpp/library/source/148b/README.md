# Split lighting with colour gels

A fluted scallop opens into opposing coral and blue lights, revealing a pearl that catches both reflections.

Two opposing strips of coloured light divide a neutral sculpture into warm and cool faces. The ridges break up the boundary and the glossy centre shows both sources.

## Reproduce study 590

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 108
    ./run.sh

Find the proof in `src/148/scratch/` and the silent six-second film in
`clips/148b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `aba9068ae6221efad26fe8f7828e904baebc6566f04bd1bcc71169db98b3d865`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/148/`, the program enters at `main.cpp:136`. Start editing at
`main.cpp:27`. main.cpp Jewel::valve, Jewel::shadeMap, Jewel::layout and Jewel::expose

Both shadow cameras receive the same moving geometry that forms the primary picture.

Keep the opposing gelled sources, dark sweep and contrast between ridged and glossy materials.

Replace the valves and sphere with another tactile sculpture whose recesses and polished details can reveal the two lights in sequence.

Freeze as the pearl first appears. It should carry one long catchlight before it catches both. Follow the colour change around a rib to confirm the split is coming from the lights.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
