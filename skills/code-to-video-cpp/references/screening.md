# Four short audience tests

Give a fresh viewer only the media for the current step. Keep the interpretation out of the filename and prompt. Write down their first words and the moment that gave them the idea. Some of the listening material uses AI-generated audio from OpenAI.

## Who decided?

1. Play [A](footage/study-a.mp4). The blue car has lost power. Where does it want to go? What will happen next?
2. With another viewer, play [B1](footage/study-b1.mp4) then [B2](footage/study-b2.mp4). Ask the same questions.
3. Play [C](footage/study-c.mp4). What caused the turn? Which detail changes your answer?

Read the [director’s notes](direction.md) afterwards. The third reading is informed. These are different working cuts, so a change in response suggests what to investigate.

## What can you hear?

Listen with the picture hidden. In [recording A](footage/room-a.wav) and [recording B](footage/room-b.wav), what is closest to you? What changes around 1.4, 6.3 and 8.8 seconds? Which sounds could belong to something else? Keep the first answers. Reverse the order for a second listener.

## What made the sound?

Play [the sound alone](footage/cue.wav). What moved, what touched and when did it stop? Then play [the shot](footage/listen.mp4). Did the picture change your mind? See the [sound notes](sound.md) for the sources and the AI performance in recording B.

If your reviewer needs a video container for a WAV, set `file` to one recording and use this temporary copy. Keep a different path for each test. Check the original WAV as well if you suspect compression noise.

```sh
tmp=$(mktemp -d)
ffmpeg -v error -f lavfi -i color=c=gray:s=320x180:r=24 -i "$file" -map 0:v:0 -map 1:a:0 -c:v libx264 -pix_fmt yuv420p -c:a aac -b:a 288k -shortest "$tmp/listen.mp4"
```

## Which hand holds the tool?

Play [both poses at speed](footage/grip.mp4) with no added sound. Ask which hand could actually use the tool and why. Let the viewer point to the exact place that gives it away in [slow motion](footage/grip-slow.mp4). Then check the [contact study](motion.md).

## Source editions

The [clip index](sources.csv) gives original and excerpt hashes, with zero-based frame or sample ranges ending just before the last index shown. The original Night Shift studies use the remastered films and the matching `Night Shift - C++ Source.zip`. Film 38 uses `Second Programme - C++ Source.zip`. The silent grip pair is rendered independently using `film53/studies/grip` from `Third Programme - C++ Source.zip`. The A–C comparisons are rehearsals. They can differ from the released films. Use the included excerpts if the source editions are unavailable.
