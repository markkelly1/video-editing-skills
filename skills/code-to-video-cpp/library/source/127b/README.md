# White seamless packshot

A pleated porcelain teapot pours a thread of amber tea, leaves one last bead in the air and settles beside the cup.

Broad reflections break into fine scallops over white glaze while soft shadows pin the feet to an almost white floor.

## Reproduce study 506

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 95
    ./run.sh

Find the proof in `src/127/scratch/` and the silent six-second film in
`clips/127b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `bd1d20ebae42a78c5173b76095a6db739e146bd08a16135ceeb0cb84d0c235d3`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/127/`, the program enters at `main.cpp:216`. Start editing at
`main.cpp:47`. main.cpp uses Service::teapot and Light::shade with Stage::develop in studio.hpp.

Stage in studio.hpp samples curved patches, depth and smooth surface normals before the lighting pass.

Keep the offset between the white background and the diffuse glaze, and let the foot shadow loosen as the model lifts.

Replace the surfaces in Service and set the moving contact heights in Pour and Light::background to match the new object.

Watch the high shoulder and the top of the handle through the lift. If either disappears into the white set, lower the diffuse key before narrowing the highlight.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
