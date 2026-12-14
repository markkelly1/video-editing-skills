# Tilt-shift time-lapse photography

A cyclist overtakes the red harbour tram just as a launch speeds past in the opposite direction.

A high oblique view and a sharply tilted plane of focus turn a whole waterfront into a working model. The traffic sorts itself into bands of different speeds.

## Reproduce study 612

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 81
    ./run.sh

Find the proof in `src/153/scratch/` and the silent six-second film in
`clips/153d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `1f30111d4272e8a1e329851823b7bc19b5727b39b3a9c0e95e5b6e73bdda89a2`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/153/`, the program enters at `main.cpp:95`. Start editing at
`main.cpp:2`. main.cpp TimeLapse::harbor stages traffic.hpp Traffic::tram and Traffic::bicycle against town.hpp Quay::street. lens.hpp Stage::print applies the tilted focus.

The camera and geometry produce both the shadowed view and the per-sample distances used for blur.

Keep the high vantage, narrow sloping focus and several opposing streams of motion.

Choose another busy site and align the lens tilt to the route of the principal vehicle or performer.

Pause on the passing cyclist. The tram windows should still resolve individual passengers while the road and launch soften. Check that the wheel rims stay on the paving.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
