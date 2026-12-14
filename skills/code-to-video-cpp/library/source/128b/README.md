# Digital rain

A humpback breaches through falling green code, scattering letters from its back before its flukes slip out of sight.

White-green heads race down columns of dimmer type. A turning body briefly carries the same alphabet on its skin.

## Reproduce study 510

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 61
    ./run.sh

Find the proof in `src/128/scratch/` and the silent six-second film in
`clips/128b.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `f8508475f3e27a8517aefea2992dddb4b349a85d095f4e8803f8b882c374a665`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/128/`, the program enters at `main.cpp:230`. Start editing at
`main.cpp:85`. main.cpp Scene::curtain, Scene::whale and Scene::spray with Font::cast in type.hpp

film.hpp supplies the camera, triangle depth buffer and two scales of optical glow.

Keep the register of Font::cast, the staggered light pulses in curtain and the separate foreground exposure.

Replace whale and give spray the position and tangent of the new subject at each launch time.

Pause when a large character crosses the throat. The glowing pleats must still show through, and the smallest code behind the animal must keep its rows.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
