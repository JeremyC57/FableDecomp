# Landing fix3_r2 (2026-12-10, account A, agent FIX3): 0x00BF8810 CLandscapeBackgroundTreeNode::UpdateStaticLOD, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(794v912); full scan 2026-12-09). Re-authored on the shared headers, symbol
unchanged; RELOCATION_MATCH non-strict and strict, test PASS; pk 2 EQ / 12 inline NOADDR, no NEQ; purity genuine.
- Headers (add-only, default-off; ppid over a full copy of the include tree, PPID.txt): engine/CLandscapeBackgroundTreeNode.h
  FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATICLOD (GetDesiredLODBand; private ProcessLoadTask, StartTreeLoadTask, StartPatchLoadTask in PDB
  spelling); engine/CEngineCamera.h FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX (ClipWorldSpaceBoundingBox as FABLE_FORCEINLINE, the
  ClipSphere precedent: retail has no out-of-line copy; plain inline leaves a call, 677v912; /d2inlT91..150 changed nothing).
- Table: three adds, witness 00bf8810: the private (AAE) PDB spellings of ProcessLoadTask, StartTreeLoadTask, StartPatchLoadTask.
- NAME_FIXES (follow-up, not applied): StartTreeLoadTask 0x00BF6530 and StartPatchLoadTask 0x00BF65B0 are landed with public (QAE) spellings
  (definers' local models, and caller 0x00BF8030); both PDB sets have them private (AAE). Until those rows are respelled each address carries
  both spellings; then the two QAE bindings (witness 00bf8030) are deleted.
- Debt: candidates/background_tree_static_lod_compiled.h has no includer left.
- Tracker: 00bf6530 and 00bf65b0 agree_unverified -> split_fixable until fix3_r4 (landed right after) deletes the QAE bindings.
