# r2_tree_staticlod (agent FIX3)

Row: 0x00BF8810 `CLandscapeBackgroundTreeNode::UpdateStaticLOD` (Ego_r 00a40e40, FableWin 02de4630; 912 bytes).
HEAD DIFFER(794v912) / strict LEAF_MISMATCH: a reconstruction on the old `candidates/background_tree_static_lod_compiled.h` model.
New: RELOCATION_MATCH non-strict and strict, test PASS, on the shared headers.

## What changed
- `rows/00bf8810.cpp`: re-authored from the FableWin debug copy (02de4630; statement order, locals cam_pos / visibility_flag /
  desired_band / remapped_patch_band / patch / branch / status) on `engine/CLandscapeBackgroundTreeNode.h` + `engine/CEngineCamera.h`
  + `engine/NEngineInternal.h`. The C3DVector dot inside the frustum test is the ZYX order (FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX).
- `HEADERS/engine/CLandscapeBackgroundTreeNode.h`: add-only opt-in FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATICLOD declaring
  GetDesiredLODBand (public) and the private ProcessLoadTask / StartTreeLoadTask / StartPatchLoadTask in their PDB spellings.
- `HEADERS/engine/CEngineCamera.h`: add-only opt-in FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX: the FableWin
  ?ClipWorldSpaceBoundingBox@CEngineCamera@@QBE_NABVC3DBoundingBox@@@Z (debug 02CCA370) as a header inline.
- `tests/00bf8810_test.cpp`: new test (includes the row; recorders for the callees; raw nodes with fake sub-node vtables).

## Inline budget
ClipWorldSpaceBoundingBox has no out-of-line copy in Fable.exe or Ego_r (inline at 0x00BF8A96..0x00BF8B2E). Plain `inline` leaves a
call (DIFFER 677v912); /d2inlT91, 100, 120, 150 changed nothing. So the header spells it FABLE_FORCEINLINE, the same device and reason
as CEngineCamera::ClipSphere already in that header (owner's 2026-11-01 helper rule). No per-row flag.

## Tables
- TABLE_CHANGES.tsv: 3 adds (ProcessLoadTask, StartTreeLoadTask, StartPatchLoadTask in the private PDB spellings, witness 00bf8810).
  None exists in reloc_bindings. ProcessLoadTask's AAE spelling is what the landed definer 0x00BF84C0 already emits.
- NAME_FIXES.tsv (NOT done here): the landed public spellings ?StartTreeLoadTask@...@@QAE... / ?StartPatchLoadTask@...@@QAE...
  (definers 0x00BF6530 / 0x00BF65B0, caller 0x00BF8030) are wrong; both PDB name sets have them private (AAE). Until they are
  respelled the table carries two spellings for each of those addresses.
- EXPECTED_MOVES: header-only (symbol unchanged). No catalog, descriptive-name, T3 or hand-table change.

## Debt
- `rebuild/include/candidates/background_tree_static_lod_compiled.h` loses its only includers (the old row and its test) once this
  lands; only pending hand-back mirrors and a naming STATUS.tsv mention it.

## Landing order
Independent of r1_lbp_loadcomp (different headers). The NAME_FIXES respell touches 0x00BF8030, which r1 also replaces: respell it
after r1 lands.
