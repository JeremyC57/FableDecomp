# Landing fix6_r1 (2026-12-10, account A, agent FIX6): 0x00BFE050 CLandscapeLayerMesh::LoadForeground, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(791v2218) non-strict, LEAF_MISMATCH strict; full scan 2026-12-09). Ruling
RN-FIX1-1 option (a): a local Ego_r model of the quarantined class (FAB1's CLandscapeLayerMesh model). RELOCATION_MATCH PASS non-strict and
strict; new test; purity genuine (plain C++, no flag or pragma).
- Self: the PDB `?LoadForeground@CLandscapeLayerMesh@@QAE_NAAVCDataInputStream@@AAVCEngineTexturePalette@@@Z` (bound by fab1_r1).
- Headers (add-only, default-off, FableWin.pdb inline accessors, one PDB each; ppid 295 includers identical): engine/CEngineResourceManager.h
  TERRAINPROCEDURALSOURCE, engine/CEngineLandscapeRenderer.h GETMESHBUILDER, engine/CEngineLandscapeMeshBuilder.h GETSHAREDINDEXBUFFER.
- No table or catalog change.
