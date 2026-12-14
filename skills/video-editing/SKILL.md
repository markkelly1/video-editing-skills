---
name: video-editing
description: Professional video editing judgement and hands-on ffmpeg workflow for talking heads, podcasts, shorts, clips, tutorials, product demos, reactions, vlogs, video essays and highlight reels. Covers dialogue cuts and retakes, pacing, hooks, J/L cuts, punch-ins, multicam, B-roll, motion graphics, screen framing, captions, colour matching, audio cleanup, loudness and music ducking. Use whenever the user wants to edit, cut, tighten, clip, caption, clean up, reframe, shorten or review a video, or asks how an edit could be better, even if they only say "make a reel", "fais le montage", "cut the boring bits" or drop a video file.
---

# Video editing

Edit through text and measurements: transcribe, decide which words stay, render with ffmpeg, then check
the result by looking at frames and measuring sound. The craft guides in `references/guides/` hold the
editorial judgement. This file says which to read and how to carry them out.

## Before cutting

1. **House rules win.** Read `references/house-rules.md`. It overrides any guide it disagrees with.
2. **Use a more specific skill if one fits.** Multicam interview rushes: `montage-interview`. Motion
   graphics rendered from HTML: `hyperframes`. A 3D or illustrated shot made from code:
   `code-to-video-cpp`. Still read the guides here for editorial decisions.
3. **Protect the sources.** Never modify, move or overwrite footage. Write everything to a new folder.
4. **Do only what was asked.** "Just add captions" means captions only. A request for a full edit means
   the whole workflow for that format.

## Pick the guides

Read the format guide first, then each craft guide it names when you reach that pass. Don't load them all.
`/name` inside a guide means `references/guides/name.md`.

| The video | Format guide |
|---|---|
| One person to camera | `talking-head` (`matt-talking-head` is one creator's detailed version: a worked example, not the user's taste) |
| Podcast or interview | `podcast` |
| Vertical Reel, TikTok or Short | `short` |
| Several clips from a finished video | `clips` |
| Screen tutorial / product launch | `tutorial` / `product-demo` |
| Reaction / documentary / vlog | `commentary` / `video-essay` / `vlog` |
| Event recap cut to music | `highlight-reel` |

| The pass | Craft guide |
|---|---|
| Words and pace | `dialogue-pass`, `fit-length`, `hook`, `split-edits`, `sponsor-segue`, `speed-through-waits` |
| Picture | `multi-cam`, `punch-in`, `frame-screen`, `b-roll`, `motion-graphics`, `find-sources`, `transitions`, `color-match`, `add-captions` |
| Sound | `clean-up-audio`, `even-levels`, `music-under-speech` |

The guides were written for the Scarlet app and name its tools (`timeline_propose`, `lip_sync`,
`web_capture`...). Those tools don't exist here. Follow the intent and look up the local equivalent in
`references/tool-map.md`. Never claim a check ran because a guide mentions it.

## Workflow

Run scripts with `python scripts/vedit.py <command>` (needs ffmpeg, numpy; `words` also needs
faster-whisper). Use `--help` for options.

1. **Inspect.** `probe FILE`, then `sheet FILE out.jpg` and look at the image.
2. **Transcribe.** `words FILE words.json` gives word times plus a readable `.txt`. Read all of it before
   choosing anything. Names are often misheard; ask rather than guess.
3. **Find real quiet.** `silences FILE`. Word times can be a tenth of a second off, so place cuts where the
   transcript and the measured quiet agree.
4. **Decide.** Write `edl.json`: the parts that stay, in playing order, each with a reason.

   ```json
   {"source": "raw.mp4", "keeps": [
     {"in": 12.40, "out": 19.85, "why": "hook: the claim"},
     {"in": 3.10, "out": 12.05, "why": "setup"}
   ]}
   ```
5. **Cut.** `cut edl.json cut.mp4`. Edges snap to whole frames so sync can't drift, and each join gets a
   short audio fade to prevent clicks. `--preview` renders small and fast.
6. **Check the joins.** `joins edl.json cut.mp4 joins.jpg` shows the frame either side of every join and
   flags speech-level sound at an edge (the opening and ending too), which often means a clipped word. Transcribe the cut and read it as
   a stranger would: doubled words, orphaned answers and dangling "as I said" all show up there.
7. **Finish.** Sound, then framing, visuals, captions, colour. Order matters: captions and graphics timed
   before the dialogue is locked have to be redone.
8. **Measure the export.** `loudness final.mp4`, plus a new `sheet` you actually look at.

## Principles that hold everywhere

- Meaning first. Never join words into something the speaker didn't say or drop a claim's qualification.
- Every cut, zoom, graphic and transition needs a reason. When unsure, leave a good shot alone.
- Cut pauses that are dead air, keep pauses that do something. Don't strip out every breath.
- A graphic must show something the words can't. Never invent a quote, post, chart or screenshot.
- Judge captions and graphics at phone size, clear of faces and app buttons.
- Over-cleaned audio sounds worse than light noise. Compare before and after.

## Reporting

Say what changed, the final length and what the checks measured. You can see frames and measure sound, but
you can't hear a performance: name the moments the user should listen to, with times. Put decisions that
are theirs, such as the choice of hook, as one short question.
