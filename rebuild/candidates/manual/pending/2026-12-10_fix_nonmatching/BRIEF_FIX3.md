# Agent FIX3 (2026-12-10): the landscape cluster and 0x00BDE390, the last FIX rows

Read `BRIEF_FIX1.md` (task, rules, environment, tools) and `BRIEF_FIX2.md` (ruling RN-FIX1-1 on quarantined headers, the hand-back format,
what FIX1 / FIX2 learned) next to this file first. Everything there holds except the points below. You are the only agent running.

## Where things stand
FIX1 and FIX2 closed 16 rows; the coordinator is landing them run by run. Their notes and runs are examples to copy from:
`$S/w23/agentFIX1` and `$S/w23/agentFIX2` (NOTES.md, STATUS.tsv, runs/; read-only; you may copy their `tools/` and fix paths). FIX2's r3_preload,
r4_sold and r5_combproj are the latest accepted form (r5 also shows a catalog rebound: REBOUNDS.tsv).

Your worktree `W=$S/w23/wt_BEH69` is at main 112cafc699 (FIX1 t1 + r1 landed). Headers changed by runs that are NOT yet in your worktree
(take them from the run's `HEADERS/` if you need them, and build any change of yours on top of that version, saying so in the README):
- engine/CScriptedMapBrush.h (FIX1 r2_brush_theme); engine/CLocalDetailCacheMap.h (FIX1 r4_ldcm_open, then r5_qt_loadheader: use r5's);
- engine/CEnginePrimitiveManagerMeshBase.h, CGraphicInfoFrame.h, CEngineInternalPrimitiveMorphInfo.h, C3DMeshMaterial.h (FIX2 r3_preload);
- engine/CStateBlockFunctionSold.h (FIX2 r4_sold).

## Your list, in this order
1. CLandscapeBackgroundPatch: 0x00BE8920 LoadCompressed, 0x00BE7D70 Load, 0x00BE6F70 Render.
2. CLandscapeBackgroundTreeNode: 0x00BF8810 UpdateStaticLOD, 0x00BF7400 LoadHeader.
3. 0x00B687D0 CEngineLandscapeRenderer::BuildThemes.
4. Quarantined classes (ruling RN-FIX1-1: local model or a promotion under its conditions, one promoted class per run):
   CEngineLandscapePatch 0x00BF3A90 LoadHeader, 0x00BF4130 LoadTextures, 0x00BF4220, 0x00BF3B60, 0x00BF4570 RenderForeground;
   CEngineLandscapeMap 0x00BDD0E0 OpenStaticMap (T3 nf491 0x00BDD0E0: a class-type stand-in CEngineStaticMapFileBlockManagerRef ->
   CEngineStaticMapFileBlockManager in a candidates header stub; if your re-author resolves it, put the line in T3_PULL.tsv), 0x00BDC510
   UpdateForeground; CLandscapeLayerMesh 0x00BFE050 LoadForeground.
5. 0x00BDE390 (FIX1 DEBT): it models CQuadTreeElement at global scope, binds the wrong spelling
   `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z` to 00bde290, and its own leaf is misscoped (PDB
   `?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@...`). Re-author it nested in CLocalDetailCacheMap on FIX1 r5's header, delete
   the old binding (TABLE_CHANGES `delete`) and bind the PDB spellings; the ctor, UnloadStaticContents, CObjectCacheGroupCollection::LoadHeader and
   vtable symbols move with it (check T3 nf301 0x00BDDF30, whose binder is 0x00BDE390: if your run resolves it, T3_PULL it).
FIX1 expected 0x00B687D0, 0x00BF4570, 0x00BE6F70 and 0x00BFE050 to be hard (current build far below retail size): try them, but keep the
50-grade budget, then write an ESCALATE note (closest form, residue, hunk summary) and go on. A row that cannot be matched is a plain
"cannot match" in your report: the coordinator moves it to UNMATCHED_ROWS.

## Hand-back reminders (what cost landing retries)
- rows/<addr>.cpp for every row, tests/<addr>_test.cpp for changed tests; no rows/rebuild tree; no oracle.tsv; no file over 400 KB.
- RESULTS.tsv old/new = bare mangled symbols. EXPECTED_MOVES.tsv uses naming_status values (agree_pdb, standin, unmeasured, rtti_identified ...),
  not grades; leave it header-only if you expect none.
- TABLE_CHANGES `add` lines must not already exist in rebuild/oracles/reloc_bindings.tsv (the lander counts them as duplicates).
- A row in any T3_PORT_QUEUE.tsv line's address column is held at landing unless your run resolves that line (T3_PULL.tsv).
- Keep each run small (at most 3 rows whose HEAD tests TCC_FAIL: each hangs 180 s in the HEAD regrade).

## Environment
Your dir `A=$S/w23/agentFIX3` (write only there). Run no git command. About 4 GB free disk: keep $A under 300 MB, delete sandboxes as you go.
