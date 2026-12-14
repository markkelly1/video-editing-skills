# Sports broadcast opener

A spinning football comes through a crown of folding blades as gold and blue fins sweep past the lens.

An orbiting camera catches two arcs travelling at different speeds around a single sporting emblem. The open blades close into a crest as the orbit settles.

## Reproduce study 560

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 105
    ./run.sh

Find the proof in `src/140/scratch/` and the silent six-second film in
`clips/140d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `bf0860f7703ec9b8e94b65327fb62c0444794318ebeb05772ee7bc5b48301743`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/140/`, the program enters at `main.cpp:270`. Start editing at
`main.cpp:26`. main.cpp uses Cue for timing, Arena::football for the stitched shell, Arena::stadium for the rotating set and Broadcast::print for the shutter and lamp glow.

The mesh camera in studio.hpp handles all three shutter samples with a separate depth pass for each.

Keep the staggered sweep, a clear sporting silhouette and the return to a centred emblem.

Exchange the ball for equipment from another sport, resize the aperture and choose two team colours for the blades.

Watch the closest pass at thumbnail size. The gold sweep should briefly lead the eye along the ball, with the black pentagons still readable against the silver blades.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
