# Making movement legible

## Separate a good performance from a bad joint

Watch the [conductor and auctioneer](render-library/Watch.html#portrait/a/d) and the [grip and camera comparisons](render-library/Watch.html#craft). The conductor’s glance moved 11.6 mm by frame 6, while the head had barely turned. At frame 16 the head had turned 9.7° and the coat just 1°. The baton was still raised at frame 28. Preserve that sequence of attention even if you change the cadence.

His index finger also entered the shaft by up to 5.88 mm. Measure signed distance to the surface for each finger and palm. On a new hammer grip, the closest sampled points stayed within 0.06 mm of the surface, yet the wrist bent 66–71° from the forearm. Moving the elbow brought the deflection down to 7–23°. These figures describe this puppet and grasp. Check the reverse side too. Sampled distances can miss penetration between points and poses.

In Freewheel the camera inherited a sudden change in steering. Four background displacements of 18.3, 11.2, 1.6 and 2.6 pixels became 11.7, 10.8, 10.0 and 9.3 pixels with a softer mount. Timing stayed at 24 fps. Measure the projected motion before changing frame rate.

## Stage the shot before polishing it

Use the same action to compare styles. A chase in a woodcut might carve a trail of light out of a dark street. In a lens-based world the same pursuer might first appear in the reflection on a moving bus. In both, check where the eye goes just before the reveal. Decide which details should disappear at distance.

A wide view can establish who owns a hand. A side view separates a failed launch from a retreat. An overhead can reveal a hidden route. A reverse can show who was listening. Give each angle a distinct piece of information. If the camera travels, track the subject in screen coordinates as well as world coordinates. A well-eased pan and a well-eased paw can add up to a one-frame leap.

## Test the performer before the finish

For a character film, inspect what actually creates the visible body. A 3D skeleton can still drive flat polygons. Trace one cheek, elbow and cuff from the pose to the pixels. If they are filled screen-space shapes assembled in layer order, reject the approach. This includes bespoke path rasterisers and textured cutouts in otherwise dimensional sets.

Rehearse a revealing action in plain light. As a human head turns, the bridge of the nose should hide the far eye and the jaw should turn into the neck. As an arm reaches past the lens, the upper arm should shorten in perspective, the sleeve should fold and the fingers should wrap around the object. Check the changing silhouette and shared contact shadow in motion. Sliding features, accidental hinge seams and a pasted-on figure call for rebuilding the form. A carved miniature can have a real hinge or eyes painted on wood. Test how the hinge takes weight and the paint turns out of view. Judge the anatomy of the intended subject. Keep the range of styles through sculpted clay, carved surfaces, fibres, translucent materials or brush marks attached to moving geometry.

## Fingers first

Rehearse an open hand, a pinch on a thin flexible strip, a lift, a turn, a handoff and release. Use the actual prop whenever possible. Show the shoulder and elbow in one version, the pads in another. At the decisive instant, render a clean side view without motion blur as well as the intended lens.

1. Sculpt the palm as a cupped volume with a curved knuckle row. Give each finger its own length, taper, pad, nail plane, web and resting bend. Attach the thumb through the fleshy base in the palm. Turn it across the palm to oppose the working finger. Keep space between digits where the pose permits.
2. Work back from contact marks. Solve joint rotations, then rebuild each link from a unit direction and its fixed length. Give the thumb its own axes. Carry forearm twist into the wrist, open the elbow on a stable bend plane and let the shoulder blade and torso contribute. If the target is out of reach, reblock it. Recheck the fingertips after every correction to the arm.
3. Meet the two faces of the prop with opposing pads. Use the actual thickness, curvature and flex in its local coordinates. Measure separation, penetration and tangential drift under load. Deform soft tissue, cloth or leather where it takes pressure. Recompute normals and shadows through the shutter. Preserve contact through the cut. Support changes before release and recoil.
4. Animate a specific grasp. One digit searches, another braces, a late one gives the game away. A small object can rest across three fingers before the thumb secures it. Avoid uniformly delayed curls. Compare a hesitant hand with a practiced one.

An actual failed pinch moved the endpoints by interpolation. One thumb link grew from 24.67 to 41.86 mm. Reproduce the error with the optional [C++ check](../scripts/check_bones.cpp).

```sh
c++ -std=c++17 -O2 "$SKILL/scripts/check_bones.cpp" -o check_bones
./check_bones --demo
./check_bones 1 < thumb.txt
```

Set `SKILL` to this skill directory. Log one chain at a time after constraints, before projection. Each line is a strictly increasing time followed by x y z for each joint in order. Use a known good resting pose first and include shutter samples. The argument is a percentage. One percent is a useful warning for rigid segments, with deliberate squash or stretch judged separately. The demo succeeds if it detects the fault. Normal runs exit 1 for drift, 2 for invalid data. Stable lengths alone tell us nothing about pressure, joint limits, grip or acting.

In the original watch handoff, `film20/parish/hands/fingers.hpp` solves the links, `palm.hpp` builds the web and `bequest/contact.hpp` checks signed distances to the moving strap and case. The skin gives, the nail stays firm and the wrist sinks. [Compare the actual transfer](footage/handoff.mp4).

For a strap centred at point `p` with unit normal `n` and half-thickness `h`, measure the opposing **skin surfaces** in one local cross-section. The gaps are `dot(padA - p, n) - h` and `-dot(padB - p, n) - h`. Positive means air. Negative means intrusion, so account for visible compression. Check both pads are over the strap and follow their contact points along it to catch sliding. For curved surfaces update the local section at each contact. Now try a willing release and a reluctant one. The same firm grasp should read as two different decisions.

**Can the hand reopen the blades?** Compare [two grips in motion](footage/grip.mp4), then [watch at quarter speed](footage/grip-slow.mp4). These are silent C++ rehearsals for *The Sitting Tenant*. The slow one evaluates the rig at 96 Hz. The rivet, spring, light, lens and bone lengths match. On the left the hand touches both rings, yet the scissors seem to float. On the right the thumb pad sits behind the upper rim and the forefinger hooks over the lower one. The spring opens the blades against both pads. Follow the yellow edges through the entire cycle. With the third programme source, run `bash film53/studies/grip/print.sh` to rebuild the test.

**Follow the release.** A credible pinch can fail once the fingers let go. In *No, Thank You*, a cord passed through a knuckle as the operator lowered her hand. The repair opens the fingers, clears the lead and then drops the wrist. Check the whole mesh against nearby objects, including other fingers, cuffs and cables. Inspect between frames on quick movements and through the actual lens.

## Faces in light

For dialogue, profile changes or precise reference work, follow [the performance study](performance.md) from skull registration through lips, gaze and throat. It includes a way to compare projected measurements across revisions.

Model the skull under the expression. Check jaw under ear, cheek wrapping into the socket, lids following the globe and the jaw connecting to a neck that can turn over the collar. Aim both eyes at one target in space. Let the lids, brows, lip corners, head and shoulders respond on different beats. Play a reaction without its soundtrack. Where does the person first know, and where do they decide to act?

Turn from front through three-quarter to profile. The far eye disappears behind the nose through occlusion. Test a moving light and a still one. Look for a catchlight that belongs to the source, lid and contact shadows, colour carried by bounce, and different highlights on cornea, dry skin and lip. If using skin diffusion, keep it inside material and depth boundaries. Check for waxy faces, bright seams between fingers, dark nostril holes and crushed eyes. For a toy, follow the actual paint, weave, seams and reflectance of its material.

## Performance with weight

- **Find the thought.** In *Concerto*, the baton and white hair read against the orchestra even at a distance. The eyes move towards a disturbance while the conducting hand tries to go on. The head, collar and coat follow at different moments. Opening a palm turns accusation into an invitation. Choose the part trying to hide a feeling and the part that gives it away.
- **Find the support.** Mark the supporting foot, seat, rail or moving platform. Shift the centre of mass before lifting a foot. Roll the load through heel, sole and toe. Counterturn pelvis and ribs, let the free limbs respond, and give a landing a compression and recovery. Decide which part stops last. A stylised hold can retain one sign of pressure or breath.
- **Connect the body.** Block rib cage and pelvis as volumes. Build the neck into the shoulders, the upper arm through the shoulder, and the jaw under the ear. Check front, profile, back and the actual foreshortened view. At a reach, carry the shoulder forward before extending the arm. For two-bone solves, keep segment lengths stable and use a continuous bend direction near full extension.
- **Give contact one owner.** The offered hand, the returning hand and the prop use the same moving contact point. Give each side its own approach and release. Verify the actual surface, including sleeves and the thickness of a handle. Once a palm lands, spend the squeeze in the fingers and the cloth. Test contact in the support's local space. Inspect projected silhouettes for floating wrists and merged profiles.
- **Let characters answer at different times.** A command can stop an animal while the rider's weight carries on. In an embrace one arm can catch weight, the other arrive later. Give a listener something to do with what they heard.

If a close-up fails, try a better construction or a more telling view. A back, reflected glance or interruption can protect a secret. Make the choice serve the scene.

## Light, scale and continuity

For realism, fix scale and the source of light before tuning the finish. Try the same grey material across the set. Check weight at the floor, contact shadows, reflected light and what the highlights say about curvature. Then vary roughness, thickness and wear where use would leave marks. A fingerprint on the lifted edge tells us more than noise across every surface. For graphic work, try the equivalent test with two flat values.

For a change of era or medium, choose what stays registered. In *Twelve Steps*, both versions of the tree share a fork, a root and joints in the wall. Light, traffic, boats and people trade places at different moments. Project the shared landmarks through both cameras and check their positions throughout the change. Let one thing keep moving through the join.

## Material and time

Pick a material behaviour that reveals the event. Steam catches in scored crust and trails the moving loaf. Fine ash cuts light before coarse debris arrives. A wet foot lifts out of its reflection and leaves a disturbance behind. For ink on a moving surface, a delayed stroke can convey the same inertia.

For any material being removed, test the moving boundary. Pause two frames before contact, at the cut and after separation. In *The Sitting Tenant*, a rotating tuft passed through the freshly shorn flank and looked like fleece growing back. Leave a strip under the returning blade, attach each root until the teeth reach it and take the detached lock clear of the body. Watch the far side of the silhouette as closely as the tool.

Anchor texture to the object or paper unless deliberate flicker belongs to the medium. In a style change, preserve the part the eye follows. Let a dog straddle two paintings with one gait and a real occluding frame. For physically based shots sample the changing scene, lens and light together through the shutter, average in linear light, then apply the display curve. For stop motion, record which poses last one exposure and which last two or more. Hold the texture with its drawing unless the surface is meant to boil. Check whether a continuously moving lens helps the rhythm.

Separate camera errors from acting errors. In a fast pan in *The Flying Bellinis*, the lifeguard and a fixed sign both had two outlines within one frame. More samples during the brief sweep restored a single blur. When a hand jumps against a steady background, trace its projected path and joint angles first.

Plot or print the worst few frames for support drift, contact distance, sudden joint reversals, projected speed and lost silhouette. Watch those intervals again at normal speed. A technically continuous curve can still look lifeless. Compare the contact in the preceding wide view and the close-up. Make sure a different crop has not hidden the cause of the reaction.
