# Tracing and revising a performance

Use this for a face that loses its likeness in motion, speech that feels dubbed, a difficult contact or a reference match. Start with the smallest passage that includes the preparation, action and recovery.

## Locate the first wrong moment

Watch the cut once at speed. Write down the change a viewer should see. “She recognises him but keeps smiling” gives the eyes and mouth different jobs. For an invented performance, draw on the approved sculpt, a posed rehearsal and the intended beats. Try two takes with the same staging. In one, let recognition reach the eyes before the voice. In the other, let it break through after the line. Ask what the viewer inferred before adding more movement. Preserve the chosen timing as you refine the surfaces.

When matching supplied footage, lock the edit first. Record shot boundaries, zero-based frame numbers, presentation times, lens, scale and crop. Match by presentation time if clocks differ. Compare the reference, previous take and candidate in sync. Use one crop path for all three. Keep a full view beside the detail when diagnosing a turn. Independently centring each face can hide a sliding head.

Find the first divergence, the worst frame and the recovery. Trace backwards from the user’s example. An odd profile can begin when the shoulder rises several frames earlier. Save the previous code, settings and short render before changing anything.

## Fit from the outside in

1. **Camera and body.** Check stable edges in the set. If they drift with the face, solve the camera first. Mark pelvis, shoulders, ear axis, jaw hinge and points of support. Check the order of overlapping limbs. A single view leaves depth uncertain. Use bone lengths, contact, adjacent views and a side rehearsal to reject implausible solutions.
2. **One head across angles.** Fit a common rest shape from neutral, three-quarter and profile views where available. Compare crown, hairline, temple, ear, nose tip, cheek plane, chin and jaw silhouette. Check again where a detailed portrait gives way to a smaller action model. Solve translation, scale, yaw, pitch and roll from relatively stable points such as the nasal bridge, eye corners and temples. Exclude blinking lids, pupils, brows, lips and the moving chin from that fit.
3. **Measure what remains.** Project the model back through the shot camera. Run the same measurement on the reference and trial render. Repeat unstable detections with slightly different crop positions, scales and rolls, undo those transforms and use the median and spread. Mark hidden or ambiguous features as unknown. For tiny discrepancies, trace edges by hand or check local optical flow in both directions. Reject matches that fail the return trip, cross an occlusion or follow a highlight.
4. **Repair in 3D.** A persistent offset across poses suggests a sculpt or attachment error. Drift during a turn suggests pivot, lens or depth. A discrepancy confined to one syllable suggests timing or deformation. Test one explanation per pass. Fit bounded changes to editable model-space controls, then reproject. A practical fit minimises robust distances between projected landmarks and observed edges, weighted by visibility, with a small penalty for leaving a plausible pose. Give uncertain depth less freedom when fitting a face head-on. Smooth corrections within a shot, protecting blinks, lip seals, plants and reversals. Never interpolate through a cut.

In a code-only picture, use measurements for authoring. Keep source pixels, sampled textures, image warps and tracking caches out of the renderer. Test a clean build without the reference mounted. Handle any requested original soundtrack separately.

## What to trace on a speaking face

Mark the sound or pause where the thought changes. Track the visible preparation, closure, release and recovery. Audio volume alone cannot predict the mouth shape. Check head, eyes and mouth together at speed, then inspect the suspect interval frame by frame without smoothing or interpolation.

| Symptom | Inspect and change |
| --- | --- |
| The words land but the mouth floats | Trace the upper and lower **inner** lip edges across their width, both corners separately, and the visible incisor edge. Check span, centre gap, tilt and rounding. A correct gap can sit too high. Check for a tooth or tongue mistaken for the lip. |
| The mouth opens like a hinge | Find the approach, pressure, seal and release of a consonant against the actual audio. Let the jaw continue behind closed lips. Fix upper teeth to the skull and lower teeth to the jaw. Give the tongue depth and let the lips occlude it. Carry tension into the chin, cheeks and throat. |
| A smile or stare persists through a change of thought | Track iris position relative to the eyelids, lid aperture, brow tension and cheek lift on each side. Separate the corneal reflection from the pupil. Check which feature leads and which holds back. Watch muted, then listen for the breath or emphasis. |
| The head detaches on a fast turn | Carry the skull transform and jaw into the neck rig. Follow both neck edges from behind the ears to the clavicles. Check compression against the collar, the gap below the chin and which cheek disappears. Inspect without blur, then integrate the same motion across the shutter. |

For hands and limbs, apply the same test along the whole chain. Lock the working contact, solve the elbow or knee on a stable bend plane, then inspect the sleeve, thumb, pads and prop between frames. An open hand can read as a fist through overlap alone. See [contact and weight](motion.md).

## Decide whether to keep a retake

- **Prove the change cheaply.** Render key poses at native detail under matching light and framing. Then render every frame of the beat, including both joins. Inspect the weak region at native resolution and the full performance at viewing size.
- **Get an unprompted reading.** Ask the independent reviewer to watch the candidate at speed before giving the diagnosis. What did the person feel, and when did the illusion break? Then compare aligned takes, hiding version order where practical. Ask for the first bad frame, the strongest improvement and anything lost.
- **Keep or revert.** Revisit each objection with the take, frame range, symptom, suspected cause, change and verdict. Test a neighbouring beat that was already good and a pose withheld from fitting. Retain only changes that survive playback. If repeated passes move the problem between features, revisit the shared pose, pivot or camera. Recheck the exact export using the [release review](../SKILL.md#independent-review-and-release).

## Check a measured revision

For measured revisions, use [compare_tracks.py](../scripts/compare_tracks.py) with Python 3. Supply one scalar per feature per frame in consistent units. Leave uncertain or imposed values blank, including a seal forced by the fitting code. Separate horizontal and vertical errors. Set `SKILL` to this skill directory.

```csv
shot,frame,feature,target,before,after
line,41,lip_gap_px,4,6,4
line,42,lip_gap_px,0,0,3
line,43,lip_gap_px,2,5,2
```

```sh
python3 "$SKILL/scripts/compare_tracks.py" tracks.csv
```

Compare the median, 90th percentile, largest regression and worst change in error between adjacent frames. Inspect missing intervals too. The report gives all three readings at flagged frames. Add `--json` for raw values. In this example the median improves, yet frame 42 loses the seal.

In one 4K dialogue test, the tracer imposed closure on 12 frames. Excluding them left 77 frames. Median lip-gap error fell from 2.6 to 1.0 pixels, yet frame 38 went from 0.8 to 7.6. The upper lip was within a pixel while the lower trace jumped near the teeth. Inspect those edges across frames 37–39 before changing the jaw. Check imposed closures independently. The numbers help locate a problem. The performance still has to convince a viewer.
