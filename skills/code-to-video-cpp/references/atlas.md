# Adapt a style

Run these commands in the Code to Video (C++) skill directory. The script queries a local index. Open only the selected result. In the repository root, use `python3 styles.py` instead.

| Need | Command |
|---|---|
| Match a material or motion | `python3 scripts/styles.py find "silver underwater light"` |
| Find a familiar style | `python3 scripts/styles.py find --classics "play dough"` |
| Narrow the results | `python3 scripts/styles.py find --school Painting --limit 2` |
| Find a restrained look | `python3 scripts/styles.py find --simple "glass"` |
| See filter options | `python3 scripts/styles.py facets` |
| Inspect one recipe | `python3 scripts/styles.py show 113` |
| Read the example, transfer and control | `python3 scripts/styles.py show 113 --full` |
| Locate the parts to adapt | `python3 scripts/styles.py code 113` |
| Find a nearby alternative | `python3 scripts/styles.py related 113 --limit 2` |
| Watch a sample | `python3 scripts/styles.py sample 113 ./bauhaus.mp4` |
| Get the working C++ | `python3 scripts/styles.py extract 113 ./bauhaus-study` |
| Find styles with a second subject | `python3 scripts/styles.py find --new-subject` |
| Look up the second scene by its subject | `python3 scripts/styles.py find "airport"` |
| See a second Bauhaus scene | `python3 scripts/styles.py sample 113 ./percussion.mp4 --new-subject` |
| Open its independent implementation | `python3 scripts/styles.py extract 113 ./percussion --new-subject` |

For a result marked `--new-subject`, pass that flag to sample or extract for the second scene. Follow its own README and run.sh. Compare the technique across the two subjects. A control takes away one property from the original scene and keeps the same subject.

An exact name, number or viewer link takes you straight to a recipe. Links are read locally using only the part after `#`. A descriptive query is a suggestion. Confirm it by watching the action. Use `--json` for structured results. The primary samples are silent six-second tests. This repository includes sample clips for 113 and 503 in the source checkout. The complete download includes all the clips, the paired rendering studies and the filmmaking excerpts. The code alone can reproduce each study offline.

## Carry the look to a new story

In a long brief, the subject can outweigh the visual technique. Search first for two or three clues about construction, light or timing. If the subject leads you to an unsuitable example, retry once with a different clue or a medium filter. Never assume a visual resemblance establishes the origin of a cultural tradition. Check the process described in the recipe.

1. Pick the closest performance or material. Watch the beat and check the diagnostic frame. Identify two visible properties worth carrying across a change of subject.
2. In the extracted directory, check `run.sh` and the indicated C++ functions. Read `recipe.json` only for measurements missing above. Studies 1–500 share code in groups of four. Each later study has a self-contained build. Run `bash run.sh --preview 73` for a single frame or substitute the frame from the recipe. Use `bash run.sh` for the full clip. Studies 1–500 also support `bash run.sh --control`. For later studies, the recipe suggests a change to test in a copy. See the extracted README for the build tools and output paths.
3. Keep the behaviour. Change the subject, blocking and camera to fit the brief. In the Bauhaus example, the dancer operates a hinged pleated fan. A railway porter could fold great triangular luggage racks in time with a passing train. The same weight, hinges, precise geometry and moving shadow would tell a different story.
4. Compare equal frames and full-speed motion. Is the important feature visible through the turn or at contact? Does removing it change the reading? If the identifying feature is only apparent after reading a title, strengthen the construction or staging. Retest independently for geometry, timing, acting, light and sound.

In the extracted README, follow the file and line references for this take. For studies 1–500, use `bash run.sh --frames 120 --output first.mp4`. To compile a single original program with its own timing use `--solo shot.cpp` as described in the README.

Use the [paired rendering studies](rendering.md) to check what a change actually buys. These examples demonstrate possible techniques. A complete film needs its own direction and review.
