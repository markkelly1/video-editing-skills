# Directing sound

## What did you just hear?

Play [eight seconds of effects](footage/cue.wav) for someone who has not seen the scene. Ask what moved, what it touched, what it was made of and when the action stopped. Write down the first answers. Now [play the shot](footage/listen.mp4). Which sounds did the picture have to explain?

In our listening test the hard taps and water registered. The listener guessed a counter. With the picture the taps became a dance exchange. The splash sounded like a sudden burst of noise and the three small ticks like tuned glass. This is a useful rhythm lesson. For a naturalistic shot I would rebuild the splash and the contact of the red toe.

Try the [road sequence](footage/perspective.mp4) with the screen hidden. A fresh listener identified motors at speed and a dramatic change of distance. At road level the roar recedes so far that a little landing registers around 2.95 s. The exhaust fills the frame and the mix again. Around 11 s two cars stop a hand's width apart. Leave out the crash. The audience should hear the danger passing.

## When a plausible effect tells the wrong story

Listen to [take A](footage/room-a.wav) and [take B](footage/room-b.wav) before reading on. What do you hear around 1.4 seconds? What happens at 6.3 and 8.8 seconds?

In *No, Thank You*, an infant breathes beside a telephone. Listeners heard surf in our pressure and airflow simulation. The view of the harbour reinforced that guess. We kept a tiny human catch from an AI-generated OpenAI vocal take, let the C++ model give it an uneven voiced release and sent a second, softer breath through the receiver. A fresh listener heard a breath and a distant answer with the picture hidden. The sharp knock in both studies could still suggest a hang-up. We softened it again and showed the listener catching the cord.

## Make the action audible

1. Pick the point of listening. Whose attention are we following? Which sound should disappear at the decision? Give a close source detail, an obstructed one a different spectrum and a distant one a place in the room. Preserve acoustic tails across changes of view where they belong.
2. Use the same moving surfaces for picture and sound. Track approach speed, pressure, tangential slip, material and release. For a shoe, separate heel strike, a loaded sole damping the ring, a scuff and the toe leaving. For a wrapper, buckle one crease, let adjacent creases fail at different times, stop dead in the pinch, then release the tension. A hard snap, sustained hiss and a whole sheet rattling are three different events.
3. A second stroke changes because the surface or performer changed. In a weak snow scene each push repeated the same three pressure peaks. The listener heard a motor. Drive a scrape from the blade catching real ridges. Shorten it as the blade lifts. Let snow muffle the metal. On the cleared patch, expose the metal again.
4. Print the foreground, space, music and voice separately. Play the disputed cue alone, in the mix and muted. Compare takes at equal apparent loudness. Listen quietly, in mono, then through the actual player when available. Preserve room for speech, a small reaction and silence. Do not fill the pauses with constant noise.
5. Listen through the complete encode, including both ends of every speech take. Ask a fresh listener to identify the decisive sound with no hint. A clue that carries the plot must be recognisable. A stylised sound may remain ambiguous when its intended feeling or rhythm reads. If something resembles a dropout, a machine or digital breakup by accident, fix the source before mixing again.

In the released source, `film18/sound/contact.cpp` samples the shoe before, at and after the strike. `feet.hpp` changes the transient and decay with load, wetness and the part of the sole. The isolated exercise is the unscored effects output of that renderer at 80–88 s. In `film10/dub/perspective.hpp` each listening position carries its own tail across the cut. These methods are starting points. Judge the result by ear.

## Give the voice a reason to exist

OpenAI narration is optional when the brief permits it. A remembered detail, a confession or a contradiction can change the next image. Write what this particular speaker would say to a particular listener. Try the cut with the line gone. Keep it only if it creates something the picture cannot do alone. Never explain a joke or excuse a missing shot with narration.

[Hear a short AI-generated voice test](footage/voice.wav). “That was the last summer my father let me win.” Played over a child’s victory, it could turn the triumph into a memory. Leave room for the audience to realise why. This study uses the built-in Cedar voice, asked to speak quietly to one person. The first take had an unrelated loud double thump at 4.2 seconds, well after the last word. A listener found it. We trimmed the silent gap before the thump and rechecked the entire take.

- Follow the [current OpenAI voice guidance](https://developers.openai.com/api/docs/guides/text-to-speech) for a supported model and endpoint. When available, use the installed speech workflow if compatible. Use a built-in voice and an authorised credential loader. Never put credentials in the film or its source. Clearly disclose AI-generated speech to the audience in the player or credits and any standalone handoff.
- Audition a turning point and a quiet line before committing. Set pace, relationship, pronunciation and restraint. Record connected thoughts together when possible. Screen the dialogue alone. A listener heard “married at eleven” as an age. Retaking it as “married this morning” saved the joke. Check the exact spoken words, pauses and unwanted sounds. Retake a wrong delivery instead of stretching it into time.
- Keep the accepted lossless take, transcript, direction and exact edit offsets. Decode and resample once to the edit clock, cue the picture to the performed words, and let important effects speak in the gaps. Mix in C++ with the other stems, then check the decoded result. Preserve captions and the clean take for a reproducible offline build.
