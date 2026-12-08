# Landing beh70_hair (2026-12-08): EClothingCoversArea takes its PDB enumerators (0x00893C00 + three CV_BeardyBaldyScript rows)

Agent BEH70 (brief `pending/2026-12-06_alloc_factories/BRIEF_BEH70.md`, queue `PRIORITY beh70`), coordinator account A. Agent README: AGENT_README.md.
- New add-only opt-in `FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM` in engine/fable_nscript_forward.h. It defines EClothingCoversArea with its PDB enumerators
  (COVERS_BODY_AREA_NULL .. COVERS_BODY_AREA_HORN; Ego_r, FableWin and Ego_d). Coordinator ppid: 5,803 files, 0 differ (logs/ppid.txt).
- Rows 0x00893C00 (the made-up CLOTHING_COVERS_HAIR / _FACIAL_HAIR become COVERS_BODY_AREA_HEAD = 16 / COVERS_BODY_AREA_FACE = 128), 0x00E50150,
  0x00E50210, 0x00E502E0. Objects identical to HEAD's (non-debug sections and symbols); 0x00893C00's strict stays HEADER_POLICY, as at HEAD.
- Lander: 4 landed, 0 held. Multi-target lines 21 -> 21. Tracker: no move. No table lines. pk: no NEQ.
