# BEH59 run rS1 (land_scripted): respell three CAIStateGroup vftable slot rows to their PDB forms (unblocks the nS1 Allocs)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x0094C850 | ?InitCreaturePosition@CAIStateGroup_GameMaster@@QAE_NXZ | ?InitCreaturePosition@CAIStateGroup_GameMaster@@MAE_NXZ (protected virtual) | 1 vftable dword (GameMaster 0x0128BFC4 slot 3) |
| 0x0092B3E0 | ?PracticeSkills@CAIStateGroup_SkillPractice@@QAE_NXZ | ?PracticeSkills@CAIStateGroup_SkillPractice@@MAE_NXZ (protected virtual) | 1 vftable dword (SkillPractice 0x0128AF1C slot 14); Update 0x0092B3A0 calls through the table |
| 0x00953FE0 | ?Initialise@CAIStateGroup_MazeTutorialBattleTeleport@@UAE...JJABVCCharString@@@Z | ...@@UAE...JW4EScriptAIPriority@@ABVCCharString@@@Z (4th parameter EScriptAIPriority) | 1 vftable dword (Teleport 0x0128C2D8 slot 1) |
- Changes (R522-7 / R57-3, row-local, access / virtual / parameter type only; every row adds its full PDB `// Leaf:` and a naming note):
  - 0x0094C850: `protected: virtual`; the flat CAIStateGroupBase view becomes the polymorphic retail branch (FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS),
    else the new vptr shifts every member (first try DIFFER 169 v 169). Bytes unchanged after.
  - 0x0092B3E0: `protected: virtual` (the row-local base is already polymorphic).
  - 0x00953FE0: MS forward `enum EScriptAIPriority;` for the 4th parameter of the override and the row-local base (now `virtual`, its PDB UAE form, the landed
    self of 0x008FCEC0); the qualified base call is still a direct call. The old QAE JJ binding line (witness 0x00902233) stays for its own witness.
- NF423's parked SCOPE_ONLY draft of 0x0094C850 (w22/agentNF423 batches/s1_hold) is stale once rS1 lands (its base is this row's HEAD form).
- Census: the old spellings appear in no binding line and no other source (grep of rebuild/oracles, src, tests, include; 0x0092B3E0's only in self_symbols).
- TABLE_CHANGES: none. T3: nothing retired. T3_SETASIDE.tsv: nf423 (0x0094C850 SCOPE_ONLY finalize, a later port) and nf293 (binder 0x0092B3E0 of 0x008D5110's
  CThingCreatureBase& parameter, a later port) are pulled for pre / land and restored unchanged (R47-2 / R58-2); this run answers neither.
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS 3 / 3 (logs/vland_new.log). Strict headers: HEADER_POLICY on all 3, exactly as HEAD
  (logs/vland_new_strict.log vs logs/vland_head_strict.log; R57-3).
- pk_all: EQ / NEQ 0 on all three (PK_post.tsv). vtgate2: identical to HEAD (logs/vtgate2.txt vs logs/vtgate2_head.txt): only the row-local stand-in tables
  ??_7CIntelligentPointerThing (0x0094C850) / ??_7CIntelligentPointerConstThing (0x0092B3E0), no RTTI, "retail vftable not found" at HEAD too.
- Tracker (trksim2): 3 moves rtti_identified -> agree_pdb (EXPECTED_MOVES.tsv). Witness (with nS1, logs/sim_S1): 6 / 6 RELOCATION_MATCH, control 5 / 5 reproduced.
- land_check pre: stock stops at the claim line (logs/land_check_pre.log); the no-claim copy with T3PORT = the two set-aside lines PASSES every stage
  (logs/land_check_pre_noclaim.log).
- Ports are R57-3 narrow: not strict-header clean (as HEAD).
