# LIPSYNC

## Names
- 00a43f80 std::__destroy_aux<CLipSyncFrameData*>: landed 00a44130 00a495f0 00a4af00 00a4b160 bind this spelling; CLipSyncFrameData is in both PDBs.
- 00a440f0 ??_GCLipSyncSampleData@@QAEPAXI@Z: right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00a43f80 (recipe that graded: /opt/fable_lane/p9_b5/handoff_LIPSYNC/src/00a43f80.cpp): use the recipe.
- 00a440f0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_LIPSYNC/src/00a440f0.cpp): use the recipe: the private __destroy_aux goes, the shared one is called. The harness function in it is scaffolding, not retail.

## Headers
- No header edit.

## Settled: do not decide again
- Nothing blocks: 00a495f0 emits a pick-any copy of 00a43f80, and the recipe makes the home an explicit instantiation (pick-any) with the same body.
- ~CLipSyncFrameData and ~CLipSyncSampleData are compiler-generated in both PDBs, so the header's implicit forms are right.

## Read or inferred
- Read: sources, recipes, type records. 00a440f0 graded RELOCATION_MATCH, 0 differing copies. 00a43f80 graded RELOCATION_MATCH, no differing copy (SR4/RECHECK.tsv, same code).

STATUS: READY
