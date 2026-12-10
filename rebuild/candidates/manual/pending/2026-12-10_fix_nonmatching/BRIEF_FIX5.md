# Agent FIX5 (2026-12-10): the remaining FIX rows

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format), BRIEF_FIX3.md and BRIEF_FIX4.md
(hand-back reminders) next to this file first. Everything there holds except the points below. You are the only agent running.

## Where things stand
FIX1-FIX4 closed 35 rows; the coordinator is landing FIX3 r1..r5 and FIX4 r1..r2 now. Copy from `$S/w23/agentFIX4` first (NOTES.md, the
header overlay $A/HDR and tools/, runs/ESCALATE_00bf3b60), then agentFIX3 (read-only; copy, fix paths).

Your worktree `W=$S/w23/wt_BEH69` is at main d3a089b370 (all FIX1 + FIX2 runs landed). Headers of runs NOT yet in it: take them from the
run's HEADERS/ (FIX3 r1_lbp_loadcomp, r2_tree_staticlod, r4_loadtask_respell; FIX4 r1_patch_loadtextures: engine/CGraphicInfoFrame.h,
engine/CEngineLandscapeRenderer.h) and build any change of yours on top of that version, saying so in the README. agentFIX4/HDR already
overlays FIX3's. Do not re-add a binding those runs' TABLE_CHANGES add. Table note: `?DAT_01436ea8@@3PAEA 01436ea8` is now witnessed by
0x00BDC510; if you re-author 0x00BDC510 to name GPLandscapeRenderer, hand back a `delete` for that DAT_ line in TABLE_CHANGES.

## Your list, in this order
1. 0x00BF4570 CEngineLandscapePatch::RenderForeground (FIX4 did not reach it; reuse FIX3 r5 / FIX4 r1 local model).
2. 0x00BDE390 (BRIEF_FIX4 item 2 / BRIEF_FIX3 item 5).
3. CEngineLandscapeMap: 0x00BDD0E0 OpenStaticMap (T3 nf491), 0x00BDC510 UpdateForeground.
4. CLandscapeLayerMesh: 0x00BFE050 LoadForeground.
5. The large ones: 0x00BE7D70 Load, 0x00BE6F70 Render (CLandscapeBackgroundPatch, on FIX3 r1's header), 0x00B687D0
   CEngineLandscapeRenderer::BuildThemes.
6. Only if budget remains: 0x00BF3B60 retry WITHOUT the ReadConstData FORCEINLINE opt-in (that is awaiting an owner ruling; do not land a
   row that needs it). FIX4's ESCALATE.md lists untested spellings.
Keep the 50-grade budget per row; ESCALATE note and go on; a row that cannot be matched is said plainly (the coordinator moves it out).
Hand back run by run (send a short note to the coordinator as each run is ready), and finish with the report before your context runs out:
leave room for it.

## Environment
Your dir `A=$S/w23/agentFIX5` (write only there). Run no git command. About 4 GB free disk: keep $A under 300 MB.
