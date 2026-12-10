# Agent FIX6 (2026-12-10): the last FIX rows

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format), BRIEF_FIX3.md and BRIEF_FIX4.md
(hand-back reminders) next to this file first. Everything there holds except the points below. You are the only agent running.

## Where things stand
FIX1-FIX5 and FAB1 closed or escalated the rest. Main now has all FIX1-FIX4 runs. Still landing (not in your worktree): FIX5 r1_qt_loadstatic
(engine/CLocalDetailCacheMap.h), FIX5 r2_lmap_openstatic (engine/CEngineStaticMapFileBlockManager.h), FAB1 r1_patch_loadforeground
(engine/CMemoryDataInputStream.h, engine/CEngineWaterRenderer.h; table adds ?StaticMapLoadingPriority@@3JA 0139a728, CLandscapeLayerMesh
operator new 00bfdcc0, ctor 00bfddd0, LoadForeground 00bfe050). Take those headers from the runs' HEADERS/ and build any change of yours on
top of them; do not re-add their bindings.
Copy first from `$S/w23/agentFAB1` (read-only): FAB1 matched 0x00BF3B60 by reading c2.dll's inline cost/frequency/score at its decision point
(tools/binl) and by spelling loops the way FableWin's debug code shows (`if (0) ; else for (...)` the VC6 for-scope expansion; `while (ptr)`);
its NOTES.md and README explain the method. It is the strongest lever found so far for cleanup-tail splits and register ties. Then
`$S/w23/agentFIX5` (NOTES.md, ESCALATE_00bdc510, ESCALATE_00b687d0, the 0x00BF4570 feasibility note, tools/q.py QLEN).

Your worktree `W=$S/w23/wt_BEH69` is at main 4b3b60fd87.

## Your list, in this order
1. 0x00BFE050 CLandscapeLayerMesh::LoadForeground (FAB1's run binds it; its local CLandscapeLayerMesh model is in FAB1's row).
2. 0x00BDC510 CEngineLandscapeMap::UpdateForeground: FIX5's near match. Grade against the true 1134-byte extent (FIX5 QLEN); the coordinator
   corrects the catalog length (hand back a CATALOG_CHANGES.tsv line for the size if the run lands). The open defect is the new[] count imul
   operand order at 0x00BDC6F7: try FAB1's c2 tracer / FableWin's spelling of that expression. Its run needs the `delete` of
   `?DAT_01436ea8@@3PAEA 01436ea8` (witness 00bdc510) if the row stops naming DAT_01436ea8.
3. 0x00B687D0 CEngineLandscapeRenderer::BuildThemes: FIX5's escalation (DIFFER(1509v1476)), its CLandscapeTheme ctor opt-in.
4. 0x00BE7D70 CLandscapeBackgroundPatch::Load (2983 B) and 0x00BE6F70 Render (2654 B).
5. 0x00BF4570 CEngineLandscapePatch::RenderForeground (4431 B; FIX5 feasibility note).
Keep the 50-grade budget per row; ESCALATE note and go on; a row that cannot be matched is said plainly (the coordinator moves it out).
Hand back run by run (short note to the coordinator as each run is ready). Use the verdict ACCEPT in RESULTS.tsv. Your EXPECTED_MOVES are
checked against the tracker: state the `from` you read from the current status (nstat on the table copy), not a guess.
Finish with the report before your context runs out: leave room for it.

## Environment
Your dir `A=$S/w23/agentFIX6` (write only there). Run no git command. About 3.7 GB free disk: keep $A under 250 MB.
