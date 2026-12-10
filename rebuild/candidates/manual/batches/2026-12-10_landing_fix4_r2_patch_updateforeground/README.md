# Landing fix4_r2 (2026-12-10, account A, agent FIX4): 0x00BF4220 CEngineLandscapePatch::UpdateForeground, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(615v634); full scan 2026-12-09). Local Ego_r model of the quarantined class
(RN-FIX1-1 (a); CEngineLandscapeMap is quarantined too, so only the one member it calls is declared). Symbol unchanged; RELOCATION_MATCH
non-strict and strict; new test (9 cases, SSE and x87 paths); pk_all 2 EQ (CCountedPointer<CBankFileAsyncEntry> copy ctor / dtor), 9 inline
NOADDR, no NEQ. No header change. TLC drops the Ego_r / FableWin Build/DeleteForegroundVertexBuffers calls (verified on the retail bytes).
- Purity genuine -> retail_asm: the row expands the shared engine/C3DBoundingBoxSSE.h GF_SSE_BOX_DISTANCE_SQUARED, as landed 0x00BF7DF0 and
  0x00B46280 do; no asm of its own; `// Retail-asm:` (0x00BF425E..0x00BF4298) and `// Retail-asm-helper:` lines.
- Table (witness 00bf4220, PDB spellings): LoadForegroundPatch (AAE, CCountedPointer) -> 00bf3b60; DeleteLayerMeshes -> 00bf3790;
  CWaterPatchMesh::ReleaseBuffers -> 00beaa00; LoadTextures (AAE) -> 00bf4130; CEngineLandscapeMap::IsBackgroundAtFullDetailInArea -> 00bdc150.
- Tracker: 00bf3b60 agree_unverified -> split_fixable (its landed leaf is a QAE stand-in with an invented CForegroundCountedPointer, until 0x00BF3B60
  is re-authored).
- Debt: candidates/landscape_patch_update_foreground_compiled.h has no includer left.
