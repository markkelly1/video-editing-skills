# LiDAR point cloud

A red tram clears the crossing and a parcel cyclist swings across the rails into the next sweep of blue light.

Curved rows of bright returns pick out the kerb, windows and spokes. Moving to one side exposes dark gaps where the scanner could not see.

## Reproduce study 512

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 125
    ./run.sh

Find the proof in `src/128/scratch/` and the silent six-second film in
`clips/128d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `be609b3890e019b355e9b0c07bb16aea21932217d7ef273c276d6b76f10fa1b8`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/128/`, the program enters at `main.cpp:75`. Start editing at
`main.cpp:63`. main.cpp Sweep::lidar and Sweep::deposit with Town::tram in shapes.hpp and Bicycle::person in rider.hpp

film.hpp handles perspective and nearest depth while shapes.hpp builds closed surfaces for the measuring beams.

Keep separate camera and scanner poses and preserve the empty space around missing returns in Sweep::lidar.

Replace the street and its traffic in Sweep::draw, then follow a second subject as it enters the line of sight.

Look between the spokes and below the kerb. The rings must open out along the road and the empty wedges must move relative to the objects that cast them.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
