# Eleven sequences to study

For selecting an overall look, begin with the [controlled render studies](rendering.md). Harvest and Double Act are technical counterexamples. Neither sets the visual standard.

For the sound exercise, [listen before seeing the picture](footage/cue.wav). Note the source, changes of material and any doubtful noise. Then compare the last excerpt.

For picture, pick the closest problem below. Play the excerpt once without reading ahead, then once at the same display size as your test. These are small 24 fps viewing copies with the original mix. Use them to judge staging, rhythm and how a surface behaves in motion. Inspect your own master at native size for fine detail. The source paths refer to the corresponding released edition when available. The examples stand on their own.

| Problem | Watch | Source interval |
|---|---|---|
| A gesture changes meaning | [The conductor](footage/turn.mp4) | *Concerto for Cellophane* · 13.750–20.500 s |
| Two bodies share an object | [The watch](footage/handoff.mp4) | *Five Minutes* · 38.500–44.500 s |
| A camera move changes the scale of a story | [The tower](footage/tower.mp4) | *Five Minutes* · 91.125–106.500 s |
| Optical detail only, below the overall standard | [The mirror](footage/mirror.mp4) | *Harvest* · 64.000–68.125 s |
| A cut changes whose side we are on | [The pass](footage/perspective.mp4) | *Right of Way* · 50.000–62.000 s |
| A place changes in front of us | [The shop](footage/crossing.mp4) | *Twelve Steps from the Sea* · V3 · 44.500–50.500 s |
| Sound exercise only, rejected as a visual reference | [The street](footage/listen.mp4) | *Double Act* · 80.000–88.000 s |

## Four different ways to give the image depth

Choose what to learn from each. The clips include unresolved details. Use the source edition that produced the shot when comparing code.

| Sequence | How it works | What to test |
|---|---|---|
| [The Trespasser](footage/height.mp4) · 6.5–18 s | Three-dimensional projection and depth-tested triangles under a limited palette. Shoe, wire, harbour and buildings share a camera. The quiet paper around the figure makes the plunge into the city violent. See `film16/wire/press.h`, `engrave.cpp` and `gazette/harbour.cpp`. | Can a tiny weight shift change the line under a foot? Keep the hatching fixed to its surface as the lens tips. A graphic finish can carry real perspective. |
| [Automatic](footage/machine.mp4) · 59.5–67.25 s | The drive reverses, the casing catches up and the springs compress. Light in the floor reveals what the brush has achieved. One last leaf interferes with the very lamp we have begun to read as a face. See `film02/effort/courage.h`, `last_try.h` and `light.h`. | Turn off the lamp animation. Does the chassis still show effort? Let resistance, contact and the environment do some acting. |
| [The Stole](footage/pile.mp4) · 26.333–32.292 s | A light-catching fringe turns a miniature into felt. The fibre roots come from stable local triangle coordinates. The surface normal, gravity, light and visibility determine where they lean and shine. See `film38/camera/fibre.h` in the second programme. | Follow the fur through the turn. Inspect the mouth and glove separately. A persuasive material does not certify the grasp. |
| [The Flying Bellinis](footage/dive.mp4) · 89–100 s | The glance, clasp, repeated crouch and dive use very different scales. The pair stay together as the camera reveals the drop. See `film21/nuoto/milo/together.h` and `film21/nuoto/camera.cpp.h`. | Study the staging. At 4.1 s the child's fingers still lie rather straight in the adult palm. Require reciprocal pressure and individual recoveries in a new performance. |

## Stage for the eye

**The conductor.** The player looks up. The conductor turns. A view over his shoulder finds the royal box. At about 5.6 seconds into the excerpt, the baton points at one seat. It stays there. His other palm opens. A rebuke turns into an invitation. If both arms had moved together we might have seen only a flourish.

The C++ stage builds the conductor and 42 players, yet the whole room yields to that palm. The head, eyes, coat and fingers have separate timing. The camera advances every exposure even where the puppets hold a pose for two. The lens softens distant faces, with separate treatment for fine foreground edges. See `film08/stage/maestro/pose.h`, `partitura.h` and `stage/render.h`.

[Compare two depths of field at one camera position](footage/08-focus.jpg). Above, the open palm and baton read against the orchestra. Below, the pinhole rendering puts every bow and rail in competition. Try this on your shot. First remove background tangencies through placement and light. Then choose how much context to keep in focus. Check thin moving edges for sharp ghosts.

## Make weight visible

**The watch.** The father lowers the strap. The case meets the palm about 1.66 seconds into the clip. The wrist yields. Around 3 seconds the fingers start to curl while the father still pinches the strap. His last fingertip clears it around 3.6 seconds. Watch the strap flick free. The camera follows the face of the watch through the transfer.

In `film20/bequest`, `gesture.hpp` staggers the fingers, `contact.hpp` tests the thickness of the case and curved strap against the hand surface, and `camera.hpp` places focus on the dial. At any frame we can tell who supports the watch. Test the transfer silently. Can the viewer identify the instant the giver trusts the receiver? Use an equivalent physical event in your story.

Run these three tests on a difficult pose before committing to the setup.

- [Hold face size and change the camera distance](footage/20-distance.jpg). Top to bottom, the camera backs away and the angle of view narrows. The father’s head enters on the left and the pillars change size behind the boy. With blur disabled, choose the distance that tells us whose point of view we share. Then set the aperture.
- [Move the light over a fixed grip](footage/20-lights.jpg). Top, light singles out the boy’s hand. Middle, his father’s shadow crosses it. Bottom, removing the key leaves the grip readable but less emphatic. Change the key direction before reaching for a colour grade.
- [View one pose from four angles](footage/20-portrait.jpg). Inspect eye occlusion, cheek volume, hair roots, neck and collar. The profile exposes a rather cylindrical neck. A diagnostic angle helps you see what to rebuild. It need never appear in the film.

## Give the camera something to discover

**The tower.** Follow the occupied arch. The old man becomes a speck and the frozen valley takes his place. Three pieces of the edit share a continuous 369-frame move. In `film20/ascent/lenses.h`, the camera travels on a curve while the target shifts from the man to the opening. A separate aim offset changes the composition. In `ascent/main.cpp`, the settlement, sky, air and tower contribute to a second view reflected in the ice.

Test the camera, target and focus separately. Track a near edge, the subject and a distant landmark through the move. Check relative displacement, light falloff, reflected motion and the frame where the audience first understands the geography. A locked view can do the same work when the action crosses its depth.

**The mirror.** The rim is sharp. The salt blurs and a machine resolves in the dust behind us. The lens distinguishes distance to glass from distance to the reflected subject. The mirror’s pose determines where the camera can sit. The core geometry from `film17/flat/camera.cpp` reduces to the following, with a unit normal and directions pointing away from the mirror.

```cpp
Vec3 toTarget = unit(target - mirror);
Vec3 toEye = 2 * dot(normal, toTarget) * normal - toTarget;
Vec3 eye = mirror + distance * toEye;
float focus = 1 / lerp(1 / nearFocus, 1 / farFocus, rack);
```

Move the subject or lens. A decorative sky highlight cannot provide this information. Use the actual reflected surroundings when the shot depends on them. Keep the glass defects at the surface as the reflected depth changes.

## Cut on new evidence

**The pass.** Wet glass, low shots, a rear view and the overhead disagree about whether an aggressive move is dangerous or protective. The toad, tyres, brakes and spray share road time. The cut stretches selected moments using a separate exposure clock. In `film10/intercept/clock.hpp`, `camera.hpp` and `glass.hpp`, a second view looks back into the same action. Try deleting one angle. If nothing is lost about who could see the hazard, keep it out.

**The shop.** The old roof, the street and the red umbrella give the eye stable coordinates. The glass façade, lettering, crossing signal and wet reflections change on different beats. Focus returns to the woman. For a transformation, register landmarks through one moving camera and let something alive continue through the join. Check both sides of the transition without the dissolve.

**The street.** A shoe brushes a wet surface, kicks water and leaves a pause for an answer. The camera goes in close on the red shoe. Compare the isolated effects with the mixed passage. Does the sound change with the gesture? Which part needs the picture to make sense? [Follow the contact into the sound code](sound.md). Judge each cue separately.

## When a model still looks flat

A later high-rise rescue solved its joints in 3D, projected each bone and painted sleeves along the projected lines. The city turned in depth while the actors bent like strips. Follow one cheek, cuff or hem all the way to the final pixels. In another film a fully modelled thumb changed length as it closed. Follow the [finger test](motion.md) even when the mesh is genuinely three-dimensional.

## Decide from the comparison

Describe the difference in one observable sentence. “The first hand keeps its grip as the receiver takes the load. Ours touches, then both hands reverse together.” Change the timing and compression and replay the approach through release. If the moving model cannot show that change from the needed viewpoint, rebuild it before scaling up. If the transfer is convincing and nobody cares, revisit the reason for giving the watch away.
