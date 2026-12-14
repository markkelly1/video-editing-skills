---
name: montage-interview
description: Turn raw multicam interview rushes (several cameras plus an audio recorder) into a finished AI Ireland style video, with audio sync, word-level transcript, automatic camera switching, karaoke captions, name titles, logo, loudness and a DaVinci Resolve timeline. Use when the user wants to edit, cut or assemble an interview or podcast from rushs, or says "monte cette interview", "montage", "rushs", "fais la vidéo finale".
---

# Montage d'interview

The pipeline edits through text: transcript and JSON decisions drive ffmpeg. You make the
editorial choices; the scripts handle frame accuracy.

**Never modify, move or delete anything in the rush folders.** All output goes to
`montage/<project>/`. Scripts are in this skill's `scripts/` folder. Run them with `python`.

## Project setup

Create `montage/<project>/project.json`:

```json
{
  "audio_master": "<recorder WAV, or the camera with the cleanest sound>",
  "brand": "../brand/brand.json",
  "speaker_pair": ["guest", "host"],
  "speaker_map": {"A": "guest", "B": "host"},
  "sources": {
    "guest": {"path": "...", "role": "guest_close", "grade": ""},
    "host": {"path": "...", "role": "host_close", "grade": ""},
    "wide": {"path": "...", "role": "wide", "grade": ""}
  }
}
```

Identify each camera by extracting a few frames with ffmpeg and looking at them. File dates
and device clocks are unreliable; only the sound proves that files belong together.

## Steps

1. `sync.py <project>`. Every source needs a high score, 9/9 points and a residual below
   about 30 ms. If not, stop and tell the user that file may be from another take.
2. `transcribe.py <project> --model small --language en`. Runs for several minutes: use a
   background command.
3. `speakers.py <project>`. Read `work/transcript_speakers.txt`, work out which of A/B is the
   host (who asks the questions), and set `speaker_map`. Delay clusters need to be at least
   1.5 ms apart. Cameras must be physically separated for this to work.
4. Write `edit.json` (format in `scripts/timeline.py`). This is the editorial work.
5. `timeline.py <project>`, then read the shot list.
6. `render.py <project>`. Shots are cached, so re-renders are quick.
7. `qc.py <project>`, then open each `work/qc/shots_NN.jpg` and check it. Fix and re-render.
8. `export_fcpxml.py <project>` for a timeline linked to the rushes.

## Editorial rules

- **Structure:** cold open of about 10 s, sting, host introduces with name title, guest introduced
  with name title, the conversation kept whole, host's closing call to action reused from the
  previous interview (its tail, with the closing sting), sting.
- **Keep the conversation whole** unless the user asks for cuts: the owner's own reference edit has no internal cut from the real start to the thanks.
- **Cold open:** the single strongest self-contained sentence, usually about 8 s, chosen from
  anywhere in the interview. Must make sense with no context. Captions on.
- **Captions:** cold open only, sentence case, bold italic, current word green, two or three short
  lines beside the speaker. Use `caption_layout` to set the exact lines.
- **Cameras:** the speaker's close-up by default, reframed to about 117.6% with a `crop` in the
  camera's `grade`. Break long answers with the wide about every 20 s, for 4 to 7 s. In a reference
  edit: 126 shots in 25 min, guest shots median 18.7 s, host 13.1 s, wide 7 s.
- **Never show the listener.** Set `"listener_every": 0` and `"no_listener": true` in the `edit.json` rules, so the
  wide is the only cutaway. Speaker labels can run a second late at turn changes: check each turn's first words.
- **Cuts:** only in pauses between words. Remove false starts, repetitions, off-topic set
  chatter and long hesitations; keep natural rhythm and never change the meaning of a sentence.
  Before cutting, confirm the boundary in the audio level, since word times can be off by
  a tenth of a second and gaps between transcribed words are often not silent. A cut within one
  person's speech automatically opens on another camera to hide the jump.
- **Audio:** speech at -17 LUFS, loudness range about 4.5 LU, true peak at -1 dBFS or below.
  Level each speaker separately, gate the pauses gently, compress. Never use spectral noise
  reduction on a clean recording: `afftdn` removed the top of the voice and ruined the first edit.
- **Chapters:** when asked, write one question-style title per topic with its program time.

## Accuracy

- Transcripts contain errors, especially on names and companies. Fix captions with
  `word_fixes`, and ask the user when a name is uncertain. Never invent a guest's name or title.
- Read every selected passage in full before using it, so no quote is taken out of context.
- You cannot judge tone or emotion from text. State this when presenting choices, and have
  the user watch the result before publishing.
- Report what the checks showed, including anything you could not verify.

## Brand pack

`montage/brand/brand.json` holds positions, colours and fonts, next to `bug.png` and `sting.mp4`.
The bug comes from the original logo (`logo_original.webp`). The sting was extracted from a
compressed export: replace it with the original file when available, and install Montserrat to
match the title font.
