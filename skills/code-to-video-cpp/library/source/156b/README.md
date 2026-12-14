# Product colourway lineup

A midnight blue suitcase turns to reveal mint and coral versions. The three travel handles click up in sequence.

One product gives way to a shallow fan of identical forms in three finishes. Dark fittings, the width of the reflections and a common contact shadow tie them together.

## Reproduce study 622

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 132
    ./run.sh

Find the proof in `src/156/scratch/` and the silent six-second film in
`clips/156b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 14. Its SHA-256 is `6685eb94d5be00167cc18f9506be0db83b351d4b24aed0f16fcffbb19078c7df`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/156/`, the program enters at `main.cpp:191`. Start editing at
`main.cpp:112`. main.cpp Motion, Luggage::body, ribbedFace, castor, handles, sweep and showroom with atelier.hpp Model::surface

Motion gives every instance its floor position, turn, wheel travel and extension and places its shadow on the same surface.

Keep one set of dimensions, one lighting rig and an identical camera scale for every colour.

Substitute another product in Luggage::body and use a characteristic working part in place of the telescopic handle.

Compare the three handles and count the ribs at the end. All product dimensions must match, the wheels must touch the same sweep and no colour should leak through the lead shell at the start.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
