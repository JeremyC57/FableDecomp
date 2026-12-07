# BEH58 run rM4 (land_scripted): respell 3 NCreatureMode constructors CThing* -> the PDB CThing& (R56-3), plus the landed caller 0x00743990's callee model
| address | old self (made-up) | new self (Ego_r + FableWin) | retail callers (logs/retail_callers.txt) |
|---|---|---|---|
| 0x008D81F0 | ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@PAVCThing@@@Z | ..@QAE@AAVCThing@@@Z | 0x0073A267 (Alloc 0x0073A250, unlanded), 0x008C492B (0x008C48A0 FinishAction: already references the PDB form, binding line present) |
| 0x007437C0 | ??0CModeDragonFlying@NCreatureMode@@QAE@PAVCThing@@@Z | ..@QAE@AAVCThing@@@Z | 0x00743999 (0x00743990 DragonStrafeBurninate ctor, respelt here), 0x00743CD7 (Alloc 0x00743CC0) |
| 0x00743BE0 | ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@PAVCThing@@@Z | ..@QAE@AAVCThing@@@Z | 0x00743FA7 (Alloc 0x00743F90, unlanded) |
| 0x00743990 | ??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@PAVCThing@@@Z | ..@QAE@AAVCThing@@@Z (and its row-local base-ctor declaration the PDB CThing& form) | 0x00743D27, inside landed 0x00743D10, which binds a separate made-up spelling `??0CModeDragonStrafeBurninate@@QAE@ABU0@@Z` (untouched; the address stays split: split_unknown -> split_fixable) |
- Form: rM3's (landing beh57): the class ctor's first parameter CThing* -> CThing& (declaration + definition), the base given `thing` / `&thing` (the same
  pointer), the full PDB `// Leaf:`, a naming note. Local base stand-ins keep their CThing* ctors. Tests unchanged.
- TABLE_CHANGES: the binding `??0CModeDragonFlying..PAVCThing@@@Z -> 0x007437C0` (witness 0x00743990) is deleted and its PDB form added (same witness).
  No other binding line, descriptive line, T3 line or source names an old spelling (0x008C7C00 mentions the IceTroll two-argument overload, in a comment).
## Gates
- vland --recheck-landed strict leaf (non-strict headers): RELOCATION_MATCH + PASS 4 / 4, every row with its full PDB `// Leaf:` (0x00743990's old partial
  Leaf graded LEAF_MISMATCH at HEAD, logs/vland_00743990_head.log; its own self is respelt too, so it is strict-leaf clean now). Strict headers: HEADER_POLICY x4 at HEAD and here (logs/vland_*_strict_headers.log; R57-3).
- pk_all: 0 new NEQ (0x007437C0 / 0x00743990 keep HEAD's NEQ ??1CModeDragonFlyingBase / ??1CModeDragonFlying copies, not leaf-referenced, identical at HEAD:
  lc pk_head_*.tsv). vtgate2: output identical to HEAD's objects (logs/vtgate2_diff.txt empty; GATE2 BAD on the rows' local v00 models is HEAD debt).
- Tracker: 4 moves (agree_unverified x2 / split_fixable -> agree_pdb; 0x00743990 split_unknown -> split_fixable). Witness with nM4 (logs/sim_M4): 7 / 7 RELOCATION_MATCH, 0 rows miss a pair,
  control 6 / 6 reproduced; the 6 derived slot lines are local `?v00@` stand-ins, not applied (DERIVED_skipped.tsv).
- Link (logs/LINK_R52.txt): with nM4's objects, no LNK2005.
- land_check pre: stock stops at the claim line (logs/land_check_pre.log); the no-claim copy PASSES every stage (logs/land_check_pre_noclaim.log).
