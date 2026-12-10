# Agent FIX4 (2026-12-10): the last FIX rows (landscape cluster remainder and 0x00BDE390)

Read BRIEF_FIX1.md (task, rules, environment, tools), BRIEF_FIX2.md (ruling RN-FIX1-1, hand-back format) and BRIEF_FIX3.md (hand-back
reminders that cost landing retries) next to this file first. Everything there holds except the points below. You are the only agent running.

## Where things stand
FIX1, FIX2 and FIX3 closed 33 rows; the coordinator lands them run by run. Copy from their notes and runs: `$S/w23/agentFIX3` first (NOTES.md has
leads for your rows; runs/r5_patch_loadheader is the RN-FIX1-1 option (a) local Ego_r model of CEngineLandscapePatch; runs/r1..r4 cover the
landscape background classes), then agentFIX2 and agentFIX1 (read-only; copy their tools/ and fix paths).

Your worktree `W=$S/w23/wt_BEH69` is at main 4200e618d0 (all FIX1 runs + FIX2 r1 landed). Headers changed by runs NOT yet in your worktree (take
them from the run's HEADERS/ and build any change of yours on top of that version, saying so in the README):
- FIX2 r3_preload: engine/CEnginePrimitiveManagerMeshBase.h, CGraphicInfoFrame.h, CEngineInternalPrimitiveMorphInfo.h, C3DMeshMaterial.h;
- FIX2 r4_sold: engine/CStateBlockFunctionSold.h;
- FIX3 r1_lbp_loadcomp: engine/CLandscapeBackgroundPatch.h; FIX3 r2_tree_staticlod: engine/CLandscapeBackgroundTreeNode.h, CEngineCamera.h;
  FIX3 r4_loadtask_respell: engine/CLandscapeBackgroundSubNodeSplitBranch.h (and r2's tree-node header).
Table changes of those runs are also pending (see each run's TABLE_CHANGES.tsv): do not re-add a binding one of them adds.

## Your list, in this order
1. CEngineLandscapePatch (quarantined; RN-FIX1-1): 0x00BF4130 LoadTextures (FIX3 started it: draft `$S/w23/agentFIX3/x/dev/4130a.cpp`, shape
   from FableWin 0x02DF95A0; blockers in FIX3's final notes: the CGraphicInfoFrame opt-in that exposes IsLoaded, a renderer-header opt-in for
   `?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z` 0x00B67EC0 proven by ppid, and its table add), 0x00BF4220,
   0x00BF3B60, 0x00BF4570 RenderForeground. Reuse FIX3 r5's local model.
2. 0x00BDE390 (FIX1 DEBT; see BRIEF_FIX3 item 5): re-author nested in CLocalDetailCacheMap (the header is landed now, with FIX1 r4 + r5), delete
   the wrong `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z` binding, bind the PDB spellings; T3 nf301 0x00BDDF30 (binder
   0x00BDE390) if resolved.
3. CEngineLandscapeMap (quarantined): 0x00BDD0E0 OpenStaticMap (T3 nf491 0x00BDD0E0: T3_PULL it if resolved), 0x00BDC510 UpdateForeground.
4. CLandscapeLayerMesh (quarantined): 0x00BFE050 LoadForeground.
5. The large ones: CLandscapeBackgroundPatch 0x00BE7D70 Load (2983 B) and 0x00BE6F70 Render (2654 B) on FIX3 r1's header; 0x00B687D0
   CEngineLandscapeRenderer::BuildThemes (FIX3 NOTES.md has the FableWin shape).
Keep the 50-grade budget per row; ESCALATE note and go on; a row that cannot be matched is said plainly (the coordinator moves it out).

## Environment
Your dir `A=$S/w23/agentFIX4` (write only there). Run no git command. About 4 GB free disk: keep $A under 300 MB.
