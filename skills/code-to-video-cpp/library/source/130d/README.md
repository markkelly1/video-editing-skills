# Layered plumage in feature animation

Two lake birds trade courtship bows. Their folded crests open in turn and they close their eyes as their bills meet.

The birds answer with their plumage. A travelling hinge motion opens a jeweled fan above each head, with smaller overlapping feathers following the bow down the neck.

## Reproduce study 520

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 113
    ./run.sh

Find the proof in `src/130/scratch/` and the silent six-second film in
`clips/130d.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `8bc26608493f5dbf58f69fc5c4fbdf7c3afcf907567e01d0f1f48a24e99f92d3`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/130/`, the program enters at `main.cpp:70`. Start editing at
`pair.hpp:58`. pair.hpp Pair::Bird::coat, Pair::Bird::fan and Quill::paint build the plumage. barb.hpp Pair::Bird::fibres and main.cpp pigment finish the edges.

The lake, eyes and feather highlights share one viewing axis while both bills follow Pair::meeting.

Retain separate rhythms for the two gestures and attach every feather to a moving patch of anatomy.

Redraw the neck paths and the hinged crest in Pair::Bird for a new species, then derive the head poses from its beak length.

Step through the last second. Both bills should stay on the same point as the necks settle, the spots should stay attached to the rotating fans and the highest tips should clear the top edge.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
