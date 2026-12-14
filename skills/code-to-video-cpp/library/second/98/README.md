# The water harp

The plucked string carries a knot of light. Change the wave impulse in `tank.hpp`, the harp in `scene.hpp` or the glow in `photo.hpp`. Seeking replays the simulation up to the requested frame.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 114
    bash run.sh

The preview writes `preview-114.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `main.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
