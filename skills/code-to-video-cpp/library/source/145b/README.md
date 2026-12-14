# Haitian cut iron sculpture

A crested bird pecks a fruit on a wrought branch. The stem bows under its bill and springs back through the openwork leaves.

Dark pierced foliage holds a raised metal bird. Bright punched marks catch the light directly while the open slots leave a second, softer pattern on the plaster.

## Reproduce study 578

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 74
    ./run.sh

Find the proof in `src/145/scratch/` and the silent six-second film in
`clips/145b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `ab7882e7f1edac3eaf997ccde67426aeeacc8b0ce856219a0ddb7379eb9b006a`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/145/`, the program enters at `main.cpp:237`. Start editing at
`main.cpp:142`. In main.cpp, Metal::blade cuts the slots, garden forms the branch and bird solves the beak contact. Studio::sample in iron.hpp shades the worn iron and plaster.

The same bent strips and domed bosses form the feathers, foliage and fruit, all seen in a single depth and shadow pass.

Keep the perforations open, the ribs connected and the punched marks raised into the light.

Replace the bird and fruit with another pair of connected forms and solve the new point of contact before adding spring motion.

Look through a leaf as the camera turns. Can you see the wall, both sides of the cut edge and a moving shadow? Watch the fruit give under the beak before it rebounds.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
