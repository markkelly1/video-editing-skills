# Golden age animal cel animation

A dormouse lands under a maple leaf and takes a bow. The next gust whisks it straight back up.

A clean ink contour swells under the jaw and thins over the brow. A springy silhouette with two tones of paint plays against soft woodland brushwork.

## Reproduce study 519

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 37
    ./run.sh

Find the proof in `src/130/scratch/` and the silent six-second film in
`clips/130c.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `193cf52d4ad903d46b21926c806a3a2c3da153c703ac0446543b795f224222b4`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/130/`, the program enters at `main.cpp:23`. Start editing at
`actor.hpp:3`. actor.hpp Flight::skull, Flight::arms and Flight::sail stage the action. grove.hpp grove and plate.hpp cel separate paint and pen in main.cpp shot.

The camera projects both the painted grove and the actor while cel applies pen pressure only to visible contours on the moving layer.

Preserve the fall, compression and rebound as three distinct poses with an independently trailing silhouette.

Reshape the muzzle and ear cups in Flight::skull and change the canopy and shared grip together for another prop.

Watch the wrist, nose and far eye as the head tips up. Avoid an empty eye, a loose stalk or an outline that fattens in beads along the leaf edge.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
