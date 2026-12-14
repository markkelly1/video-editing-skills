# Video editing skills

Skills that teach AI assistants to edit video: what to cut, how to pace it, how to frame, caption and mix it,
and how to check the result.

| Skill | What it does |
|---|---|
| [video-editing](skills/video-editing/SKILL.md) | The main one. 29 craft guides (talking head, podcast, shorts, clips, tutorials, captions, sound, B-roll...) plus a tested local tool for cutting and checking |
| [montage-interview](skills/montage-interview/SKILL.md) | Multicam interview rushes to finished video, with sync, camera switching, captions and a DaVinci Resolve timeline |
| [code-to-video-cpp](skills/code-to-video-cpp/SKILL.md) | 630 visual styles with C++ source, for original 3D and illustrated shots |

## Start here

Copy the [ready-made prompt](PROMPT.md), fill in three lines and paste it into your AI.

## Teach an AI

**Claude Code.** Clone the repo and run `python install.py`. It copies the skills to `~/.claude/skills`. Start a new
session to use them. For another tool that reads `SKILL.md` folders, use `python install.py --to <its skills folder>`.

**Claude app.** Zip a folder from `skills/` and upload it where you manage skills.

**Codex, Cursor, Gemini CLI and other coding agents.** Open this repo, or tell the agent:
"Read AGENTS.md in video-editing-skills, then edit this video."

**ChatGPT or any chat without file access.** Attach `skills/video-editing/SKILL.md`,
`references/house-rules.md` and the one or two guides that fit. It can plan an edit but can't run the tools.

## Requirements

Python 3.10+, FFmpeg 7+, `pip install numpy opencv-python faster-whisper`. The first transcription needs
`--download` to fetch the speech model. After that everything runs locally.
Rendering C++ shots also needs bash and a C++20 compiler.

## Make it yours

Personal preferences live in [house-rules.md](skills/video-editing/references/house-rules.md). When an AI gets an
edit wrong, add the lesson there and every assistant learns it.

## Credits

- The craft guides are from [Scarlet](https://github.com/Forward-Future/scarlet) by Matthew Berman and
  contributors, MIT, unmodified, commit `39b9772`.
- The C++ skill is from [C++ 3D Styles](https://github.com/petergpt/cpp-3d-styles) by Peter Gostev and
  contributors, MIT, commit `839fc73`. Changed here: film review stays local instead of using an outside model,
  and Windows notes were added.

Their licences are in [licenses](licenses) and must stay with any copy.
