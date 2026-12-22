# Game character handoff

Use this when preparing an export or improving a demonstrated runtime cost. Preserve the editable sculpt and accepted visual checkpoint. Work on a separately named derivative and record its exact source revision or hash.

## Choose the representation

Record target hardware, normal and closest viewing sizes, concurrent figures and the owning project's budgets. If these are unknown, record provisional choices and the missing measurements; do not invent a universal triangle or texture cap.

- Inventory only the figure selected for export. Count evaluated geometry after modifiers, used material regions and sampled images. Hidden references, previous studies and studio geometry can inflate whole-scene totals. UV seams and hard normals can increase exported vertices even when triangle count stays fixed.
- Consolidate compatible material regions in the derivative. Palette or atlas coordinates, masks or supported vertex colors can retain distinct pigment and surface responses with fewer sections. Removing unused slots alone does not merge used sections. Preserve transparency, emissive behavior, normals and any material distinction required by the target shader.
- Size images from visible detail. Try a reduced-resolution candidate with mipmaps at the intended view and closest inspection view. Replace uniform standalone inputs with shader constants; pack masks only to a verified linear-channel contract. Compare memory, filtering and shader requirements as well as section count. Keep normal-map conventions and color spaces explicit.
- Plan LODs for the real camera range. Judge silhouette, face, attachments, seams and deformation at each transition. Keep identity-bearing geometry where visible; reduce small hidden or distant detail where the comparison supports it. A source sculpt with no runtime LODs is an unfinished handoff, unless the project records a measured exception.

## Verify the receiving engine

Record actual imported triangles and vertices, components and material sections per LOD, bones and influences, image dimensions and formats, mip/streaming settings and LOD transitions. Compare these with the source inventory; exporter settings and import splitting can change the cost. Section totals indicate submission work, not an exact whole-frame draw-call count.

Compare source and runtime renders with matched camera and lighting at portrait and figure size. Reopen the derivative and test required poses, sockets and clips. Material consolidation must retain the approved color, highlights and silhouette.

If a glove follows the hip when the arm lifts, replay the first frame that separates hand and hip. Inspect the bone influences on the glove and on vertices duplicated at export seams. For a pinched sleeve, compare a ring of vertices on the exposed arm with one at the armhole. After correcting the weights, replay the same frame and inspect the back of the shirt for distortion transferred to the next panel.

The runtime integrator owns common-pose sharing for compatible modular pieces, loading strategy and excluding superseded assets from the cook. Report those findings without changing gameplay, rig contracts or packaging opportunistically during a sculpt pass.

For runtime performance acceptance, use a revision-pinned packaged scene on target hardware with the expected concurrent figures. Use an existing suitable package and leave acceptance pending if one is unavailable. Follow the project's release authorization for any new package. Editor measurements support internal comparisons. Record frame timing and relevant CPU/GPU, memory and streaming measurements before and after. A functional smoke test or successful import establishes neither a frame-rate budget nor visual approval. Keep the source review, export/import verification and performance results separate in the handoff. For Editor before/after comparisons, use the [performance comparison](../../game-playtest-audits/references/performance-comparison.md).

For Unreal-specific decisions, consult the current primary documentation for [rendering budgets](https://dev.epicgames.com/documentation/unreal-engine/guidelines-for-optimizing-rendering-for-real-time-in-unreal-engine), [skeletal LODs](https://dev.epicgames.com/documentation/unreal-engine/skeletal-mesh-lods-in-unreal-engine) and [modular pose sharing](https://dev.epicgames.com/documentation/unreal-engine/working-with-modular-characters-in-unreal-engine). In particular, sharing a pose does not by itself reduce material sections or render-thread submission cost.

## Check movement and export at handoff

Compare the first and last frames of a loop and the frame of maximum motion. For a non-looping entrance, check the final pose and the [transition back to idle](../../3d-model-review/SKILL.md#check-the-fit-in-motion) in the receiving engine. On a two-handed carry, inspect the grip at both footfalls and peak lift. Check planted-foot drift against a visible floor at the intended travel speed. For modular topology, inspect the shared skeleton at seams in a squat, arm raise and cross-legged pose. Compare the authoring source with a fresh import at the same camera and verify decoded material images and animated attachments. Record the exact derivative and clip.
