# Landing def72_ccsim (2026-12-09, account A, agent DEF72)

Three rows: 0x004A9B70 `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCScriptInfoManager@@@@SIXPAX@Z`, its Reset row 0x004AB370, and the destructor
0x00CB5B90 `??1CActiveEntity@@QAE@XZ` -> `??1CScriptInfoManager@@QAE@XZ` (full header port: "CActiveEntity" and its CParticleMorphManager model
were stand-ins for CScriptInfoManager and CCodeSectionManager). All three selves are in Ego_r.pdb and FableWin.pdb.
- Header: engine/CCodeSectionManager.h, opt-in `FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION`. Not strictly add-only: the size assert becomes
  `FABLE_STATIC_ASSERT_AT(29, ...)` so it keeps its old line for the two landed includers; PPID.txt shows both preprocess the same.
- Table: 5 deletes (the `Destroy_004a9b70` line and four made-up CParticleMorphManager lines witnessed only by 0x00CB5B90), 3 adds
  (DeleteData, `??1CScriptInfoManager`, `?RemoveSection@CCodeSectionManager@@QAEXVCCharString@@@Z` -> 009f03b0).
- descriptive_names: the stale style line of 0x00CB5B90 is removed.
- Tracker: 004a9b70 split_unknown, 004ab370 split_fixable, 00cb5b90 agree_descriptive and 009f0320 split_fixable (not a run row) -> agree_pdb.
Descriptive: the member name RemoveSection at 0x009F03B0 is in no PDB; the landed self of that row spells it the same inside a made-up namespace
CodeSections, so its self respell needs that row re-ported (DEF72 debt). One NEQ pick-any copy on 0x00CB5B90 is in HEAD's object too.
