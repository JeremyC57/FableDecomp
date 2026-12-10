# Agent FIX2 (2026-12-10): continue FIX1, re-author the remaining landed rows that do not byte-match retail

Read `BRIEF_FIX1.md` (next to this file) first: the task, the rules, the environment and the hand-back form are the same, except for the
points below. You are the only agent running (owner: one agent at a time).

## What FIX1 left
FIX1 closed 0x0082E3D0, 0x0082E420, 0x009E15E0, 0x008ED590, 0x00BDF010 (r4), the 0x00BDE290 respell (r5) and two test-only include fixes; the
coordinator is landing them now. Read FIX1's `NOTES.md`, `STATUS.tsv`, `DEBT.tsv`, `HELD.tsv` and `escalate/00989760/` in
`$S/w23/agentFIX1` (read-only; you may copy its `tools/` into your dir and fix their paths). Its run dirs under `runs/` are examples of
accepted hand-backs (r4_ldcm_open and r5_qt_loadheader are the latest form).

Your list, in this order:
1. 0x00A7A650 CNavQuadTree::LinkToNeighbouringMaps.
2. The CEnginePrimitiveManagerMeshBase group: 0x00BEBED0 (300 vs 302 bytes), 0x00BEC470, 0x00BEC950, 0x00BEC000.
3. 0x009DF060 CStateBlockFunctionSoldView::Apply.
4. 0x00988A50 (UpdateCombinedProjectionTransform). If it or 0x00989760 (same TU; escalated by FIX1, residue = load scheduling of
   CurrentVSConstantLayout->Ambient.Offset) comes to match, carry FIX1's held test fix for 0x00989760 (`runs/t3_tccfail/tests/00989760_test.cpp`)
   in that run.
5. The landscape cluster: CLandscapeBackgroundPatch (0x00BE8920, 0x00BE7D70, 0x00BE6F70), CLandscapeBackgroundTreeNode (0x00BF8810,
   0x00BF7400), CEngineLandscapeRenderer::BuildThemes 0x00B687D0, then the quarantined classes: CEngineLandscapePatch (0x00BF3A90, 0x00BF4130,
   0x00BF4220, 0x00BF3B60, 0x00BF4570), CEngineLandscapeMap (0x00BDD0E0, 0x00BDC510), CLandscapeLayerMesh 0x00BFE050.
6. 0x00BDE390 re-author (DEBT from FIX1): it models CQuadTreeElement at global scope, so it binds the wrong spelling
   `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z` to 00bde290 and its own leaf is misscoped (PDB
   `?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@...`). Re-author it nested in CLocalDetailCacheMap on FIX1's r5 header
   (`$S/w23/agentFIX1/runs/r5_qt_loadheader/HEADERS/engine/CLocalDetailCacheMap.h`; your worktree does not have it yet), delete the old
   binding and bind the PDB spellings; the ctor, UnloadStaticContents, CObjectCacheGroupCollection::LoadHeader and vtable symbols move with it.
FIX1 expects 0x00BEC000, 0x00B687D0, 0x00BF4570, 0x00BE6F70 and 0x00BFE050 to be escalations (current build far below retail size): try them,
but do not grind (the 50-grade budget stands).

## Ruling RN-FIX1-1 (coordinator, 2026-12-10): quarantined class headers
A class whose only header is under `rebuild/include/engine/_quarantine/` counts as header-less (EXTRA_RULES 2026-11-20). Not BLOCKED. Choose:
(a) model the class locally in the row, in the landed siblings' shape with the Ego_r.pdb layout (`ghidra_out/struct_layouts_egor.tsv`); or
(b) promote it: a new `engine/<Class>.h` with the RETAIL_MARK "hand-corrected to retail" line, every member offset and the size from
struct_layouts_egor.tsv, the RECONCILE conflict settled by cited evidence (a landed stand-in is not evidence); the _quarantine copy stays; no TU
may include both copies (list every includer of the _quarantine header); regrade (ns and strict) every landed row that models the class locally
and list them (they gain SHARED_HEADER_AVAILABLE); if any would fail strict, use (a). One promoted class per run.

## Hand-back format (the lander's; FIX1's first runs had to be converted)
- `rows/<addr>.cpp` for EVERY row in rows.txt (the HEAD source unchanged for a test-only row); `tests/<addr>_test.cpp` only for changed or
  new tests. No `rows/rebuild/...` tree. No `oracle.tsv` anywhere, no hex dumps, no file over 400 KB.
- RESULTS.tsv: `address verdict old new reason`; `old` and `new` hold the bare mangled symbol only (the lander compares `new` with the
  object's symbol); grades go in `reason`. Only ACCEPT rows that grade MATCH or RELOCATION_MATCH with PASS can land; a test-only fix for a DIFFER
  row cannot.
- EXPECTED_MOVES.tsv: list naming-tracker moves you expect (naming_status vocabulary: agree_pdb, standin, split_fixable, unmeasured ...). A row
  that goes from NOT_GRADED to graded moves from `unmeasured`.
- Report each closed run to the coordinator by message at once (address, grades, header/table/catalog changes, landing order).

## Environment changes
- Your dir: `A=$S/w23/agentFIX2` (write only there). Read-only worktree `W=$S/w23/wt_BEH69`, at main c9feb40cdc (before FIX1's landings; the
  only header FIX1 changes is engine/CLocalDetailCacheMap.h, plus CScriptedMapBrush.h). Run no git command.
- Disk: about 4 GB free. Keep $A under 300 MB, delete sandboxes as you go.
