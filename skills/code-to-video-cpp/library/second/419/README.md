# The Last Cuckoo

The cuckoo lands on the moving rail. Change the puppet in `warbler.hpp` and the spring in `exposure.hpp`. Keep the fibre pass in `lens.hpp` on take a.

Use Bash, clang++ with C++20, FFmpeg with libx264 and ffprobe. Run either command inside this folder.

    bash run.sh --preview 84
    bash run.sh

The preview writes `preview-84.png`. Choose any frame from 0 to 143.
The film writes `transfer.mp4`, a silent 1024 × 576 H.264 print with 144 frames at 24 fps (6 seconds).

Each command compiles `studio.cpp` once and streams the picture directly to FFmpeg. No external media are needed. Move existing outputs before repeating a command. Compiler, processor and encoder differences can affect the result.
