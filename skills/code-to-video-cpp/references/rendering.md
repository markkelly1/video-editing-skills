# Choosing a visual style

For a named tradition, atlas number or visual brief, use the [style lookup](atlas.md). Each result has its own working source and motion test.

Open the [render library](render-library/Watch.html) offline. Each tile plays one style. Select **All clips** to browse every take, or open a style and choose **Compare takes** to see two versions of the same action. The studies are silent. Pause the comparison and step through it with the arrow keys. The second subject tests whether the idea travels. [Film notes](render-library/Watch.html#films) separate audience comments on 25 cuts from a reading of their code. The [data](render-library/library.json) give the source cut hashes, study frame counts, code locations and shot-specific caveats.

A style is a repeatable choice about how form, light, material, movement and camera make an image. A renderer can support several styles. More samples can stabilise a highlight. A new colour can change the mood. Neither alone establishes a new style in these tests.

[Hold one performance fixed](render-library/Watch.html#medium/a/b). On the conductor, moving from amber to blue preserves the shape of the shadow under his nose. Removing fine texture barely changes the cheek. [Separate the light into ink](render-library/Watch.html#medium/a/d) and the face reads as a different medium. The fifth take also changes the timing and baton path. Use the first four to isolate rendering.

## Where to start

| Study | What to reproduce | Where to draw the line |
|---|---|---|
| [Enamel under glass](render-library/Watch.html#enamel/a/b) | Build the surrounding room. Let a broad window travel across a curved surface at a different speed from the paint. Try the tin top. | A uniform bright rim loses the room. Check that the point actually bears weight. |
| [Carved portraits](render-library/Watch.html#portrait/a/b) | Shape the socket, eyelid and ridge. Put the iris against a curved surface. Lead a change of mind with the glance. | Borrow the acting. Refit each grip. The conductor’s original pinch penetrates the baton. |
| [Translucent sea life](render-library/Watch.html#depth/c/d) | Make the thin rim, thicker interior and structures behind it respond differently to light. | Verify the weakest section against moving dark water before adding more creatures. |
| [Three-ink newsprint](render-library/Watch.html#engraving/c/d) | Shade real depth, then use the exposed paper to separate a lit bevel from the black wheel behind it. Anchor seams to the metal and press dots to the print. | A good shoe or connecting rod establishes nothing about a full human figure. |

## Where the material decides

| Study | Where the effect helped | What to try first |
|---|---|---|
| [Needle felt](render-library/Watch.html#fibre/c/d) | Fibres broke up the skunk’s stripe. The carved owl was clearer with a hard edge. | Choose where to fray the outline. Check the [paw leaving the cheek](render-library/Watch.html#fibre/a/e) under the fur. |
| [Wax pastel](render-library/Watch.html#paint/a/e) | Marks on the skirt describe a fold. Too much rubbing hides the toe leaving the floor. | Orient the marks in object space. Reduce their strength across contacts. Check the stroke during a turn. |
| [Woodblock on paper](render-library/Watch.html#print/c/e) | Strong shading makes a torn edge turn. It interrupts the cranes on a pleated fan. | Bend the ink with the paper. Fill shadows with a broad reflector before flattening the folds. |
| [Headlights at night](render-library/Watch.html#night/a/e) | The moving crest on water earns a glint. A snowbank can hide the lamp. | Check visibility from the surface to the lamp and account for the slope. Watch both sides of the ridge. |

[Ground-level macro](render-library/Watch.html#macro/a/e) works with many styles. Hold the camera at the subject’s height and compare deep and shallow focus. The crab’s second eye initially jumped 44.5 pixels between two exposures in both versions. Changing its path brought that to 3.1 pixels. A change of lens could never have repaired it.

## How to extend the collection

1. Choose a hard action and a short passage with a specific strength. State which feature deserves to survive. Keep a weaker comparison in sight.
2. Show a faithful rendering, then remove one mechanism while locking pose, light, lens, framing and exposure timing. Explain other changes. Keep all the frames around contact.
3. Transfer the idea to a genuinely different form. Ask a fresh viewer to describe the difference without the recipe. Record where the alternative wins. A colour treatment, camera choice or quality correction can be useful without counting as a separate style.
4. Inspect [movement and construction](render-library/Watch.html#craft) separately. Check the hand, neck, full silhouette, weight, edges, reflection movement and camera tracking at normal speed and frame by frame. A correct result on a prop does not certify an actor.
5. Retest a concrete repair blind. Preserve the failing control. Review estimates here are single-viewer comparisons of specific shots. They are not audience votes, a ranking of directors or proof of an entire film.

The [C++ study sources](render-library/assets/Rebuild%20the%20studies.zip) include the dependencies and instructions. Extract before compiling. In the extracted Studies folder run `bash check.sh portrait` for a short portrait proof or consult BUILD.md for the other studies. The code paths inside the viewer start at Studies. Film notes also refer to the originating production, which is separate.
