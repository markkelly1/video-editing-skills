# Circuit board macro

A red switch clicks down. A pulse crosses a chip's silver feet and lights four amber indicators in turn.

A narrow plane of focus travels over green solder mask. Reflections slip around tiny bent pins while plated holes, component markings and gold bond wires give the board its scale.

## Reproduce study 555

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 71
    ./run.sh

Find the proof in `src/139/scratch/` and the silent six-second film in
`clips/139c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `1c58279fd8cb33392164e73203e7eca7337d341a6151567a1c6967275df43c39`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/139/`, the program enters at `main.cpp:199`. Start editing at
`main.cpp:161`. main.cpp Circuit::timings, Circuit::route and Circuit::layout, parts.hpp Parts::pin and Parts::lenses, lens.hpp defocus

bench.hpp handles material reflections and contact shadows, parts.hpp builds the devices and lens.hpp resolves shallow focus from the depth buffer.

Keep the scale of the solder fillets, fine markings and aperture consistent with the width of a single lead.

Reposition the switch and load in Circuit::layout, then adjust the route points in Circuit::timings and the lens path to follow them.

Look through an unlit amber dome for the bond wire. Check that each pulse stays on its own track through both bends and reaches the correct lamp before the next one lights.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
