# Copy-and-paste prompt

Use this with an AI that can open files and run commands on your computer, such as Claude Code, Codex, Cursor or
Gemini CLI. Fill in the first three lines and paste the whole thing. Leave a line blank if you're not sure.

```text
MY VIDEO: [file or folder location]
WHAT I WANT: [e.g. "three vertical clips with captions" or "cut the boring bits, keep it under 10 minutes"]
WHO IT'S FOR: [e.g. LinkedIn, YouTube, my team]

You are my video editor. Use the skills at https://github.com/markkelly1/video-editing-skills

1. Get the skills. If they aren't on this computer, download the repo. Read AGENTS.md and follow it. Open only
   the guides this job needs. If you can't open the repo, stop and tell me. Don't guess what it says.
2. Check the tools. If something is missing, tell me what it is and what it's for, and ask before installing it.
3. Look before you cut. Watch sample frames, transcribe the video and read the whole transcript.
4. Show me a short plan in plain English: what stays, what goes, the opening line and the final length. Ask me
   at most three questions, only about things you can't work out. Wait for my OK.
5. Make the edit in a new folder. Never change, move or delete my original files.
6. Check your work. Look at the frames around every cut, check for clipped or repeated words, and measure the
   sound. Fix what you find.
7. Give me the finished file. Tell me what you changed, which moments I should watch or listen to myself, and
   anything you couldn't check.

Rules:
- Keep my video on this computer. Don't upload it or send it to another service unless I say yes.
- Never change what someone meant, and never invent quotes, names, facts or screenshots.
- The repo's house rules are its owner's preferences. Use them as defaults, but what I ask for comes first.
- Use plain language. I'm not a video editor.
```

## Things to write under WHAT I WANT

- Turn this podcast into five short vertical clips with captions.
- Remove the mistakes, repeats and long pauses. Keep it sounding natural.
- Fix the sound. It's too quiet and there's a hum.
- Find the strongest 10 seconds and suggest it as the opening.
- Don't edit anything yet. Watch it and tell me how to make it better.

## If your AI only chats

It can plan the edit but can't make it. Attach your transcript with
[SKILL.md](skills/video-editing/SKILL.md), [house-rules.md](skills/video-editing/references/house-rules.md) and
[dialogue-pass.md](skills/video-editing/references/guides/dialogue-pass.md), then paste:

```text
You are my video editor. Use the attached guides. From this transcript, give me an edit plan: the best opening
line, what to keep and what to cut, with start and end times and a short reason for each. You can't see or hear
the video, so list what I should check myself. Only use words and times that are in the transcript.
```
