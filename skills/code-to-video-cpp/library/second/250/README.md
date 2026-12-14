# Film noir

The rising umbrella reveals the open case. Change the handoff in `night.hpp` and `grip.hpp`, the canopy in `rain.hpp` and the street in `road.hpp`. Keep road triangles clear of the camera plane.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 86
    bash run.sh

The preview writes `preview-86.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `main.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
