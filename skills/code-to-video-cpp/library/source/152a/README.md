# Glossy eco-futurism

A clear bubble lifts out of a lagoon and sheds a drop. Two fresh leaves unfold above a tiny lawn inside it.

A clear glossy sphere magnifies an immaculate piece of nature. Lime foliage, cyan water and rounded white technology share the same bright sky and curved reflections.

## Reproduce study 605

This folder contains the complete scene. Inspect the C++ source and build script
before running it. Use Bash, Python 3, clang++ with C++20, FFmpeg with libx264
and ffprobe. No downloaded assets or network services are needed.

    ./run.sh --preview 96
    ./run.sh

Find the proof in `src/152/scratch/` and the silent six-second film in
`clips/152a.mp4`. Frames 0–143 run at 24 fps and 1024 × 576. The original print
used CRF 15. Its SHA-256 is `e54d1dba7bb4614dbbbc281a3c6ed821a03150cfebb22fb1740742d4848e291d`. Compiler, CPU and encoder
versions can affect the bytes. The still in `reference.webp` comes from the
reviewed film and is used only for comparison.

## Adapt the scene

In `src/152/`, the program enters at `main.cpp:158`. Start editing at
`botanical.hpp:74`. main.cpp Aero::orb and Aero::layer, botanical.hpp Botanical::garden and Botanical::blade, valley.hpp Valley::lagoon

valley.hpp builds the landscape and its water reflection while main.cpp traces the shell around a separately rendered interior.

Keep the transparent shell, clean blue and green palette, sweeping highlight and reflected landscape.

Replace the contents of Botanical::garden, fitting the new silhouette inside the sphere with room above it for the moving reflection.

Look for the droplet falling clear of the sphere and the rings it sends out. The foliage should stay readable under the white glint and its dew should move with the veins.

Read `recipe.json` for the complete technique and timing. Work in a copy and
use a fresh output name. The following takes four seconds of the existing action.

    ./run.sh --start 12 --frames 96 --output revised.mp4 --title "Second take"

For a new timeline, use `./run.sh --solo shot.cpp --frames 168 --output solo.mp4`.
That standalone C++20 program receives width, height, first frame and frame count.
Write packed RGB24 frames to standard output and send diagnostics to standard error.
Run `./run.sh --help` for all options. Use `bash run.sh` if your unzip tool drops permissions.
