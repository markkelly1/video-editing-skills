---
name: code-to-video-cpp
description: Find a C++ 3D Styles recipe or working example. Direct, animate, render and review original C++ films, including performance, camera, lighting, sound and shot revisions.
---

# Code to Video (C++)

## Find a look

Run `python3 scripts/styles.py` from this skill folder with one command below. Stop as soon as the request is answered. Leave the catalogue, viewer, media and other guides closed.

- **Number, exact name or viewer link** → `show 503` for one recipe. If the user pasted the recipe, use it directly.
- **Description** → `find "rain soaked neon reflections"` for up to three matches. Search for material, light or movement. Leave the new plot out of the query. Add `--simple` for restraint. Read just the chosen recipe with `show`.
- **Adapt it** → `code 503` identifies the entry points and what to keep or change. Use `extract 503 ./study` for an editable copy. Stop there for a source handoff. When editing, inspect the indicated functions first.
- **See movement** → `sample 503 ./reference.mp4`. The full package has every clip. For alternatives, filters and builds, see [style commands](references/atlas.md).

Substitute the chosen ID. Carry the technique to the new subject. Preserve the user's story and timing.

## Make or revise a film

Follow the [production and independent review workflow](references/filmmaking.md). Start at the requested stage. Prove the hardest beat in motion, keep approved work intact and verify the final encode. Review the exact export yourself: frames across every shot, critical motion at native cadence and measured sound. Say what you could not judge by ear.

## Local changes to this copy

- **Keep films on this computer.** Where the references ask for review by an outside model, use a local review instead. Send a film, frame or soundtrack to an outside service, including a speech service, only when the user asks for that.
- **Build tools.** Looking up, showing and extracting styles needs only Python. Rendering also needs FFmpeg, bash and a C++20 compiler (`clang++`, or MSYS2 `ucrt64` on Windows). Check for them before promising a film. If the compiler is missing, say so and ask before installing one.
- **Windows.** Set `PYTHONUTF8=1` before running the scripts, and use `python` if `python3` is missing. Upstream documents macOS and Linux, so prove one preview frame before planning a full render.
- For ordinary footage, use the `video-editing` skill.
