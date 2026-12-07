# runs/hu (DEF34 scope 2): 0x006D8AD0 CTCHeroExperience::UpdateAbilitiesForAllStats onto engine/CTCHeroExperience.h (lands AFTER runs/hs2)

| row | old self (made-up) | new self (Ego_r.pdb + FableWin.pdb) | grade |
|---|---|---|---|
| 0x006D8AD0 (46 B) | ?UpdateAbilitiesForAllStats@CTCHeroExperience_Methods@@QAEX_N@Z (row-local helper struct) | ?UpdateAbilitiesForAllStats@CTCHeroExperience@@AAEX_N@Z (private) | strict RELOCATION_MATCH PASS |

- Header: HEADERS/engine/CTCHeroExperience.h (DEF33's set) = the worktree's (identical to the repo's) + the add-only opt-in
  FABLE_RETAIL_CTCHEROEXPERIENCE_UPDATEALLSTATS (private declaration, 7 lines after UPGRADESTAT; CTCHeroExperience.h.diff). hdrcheck2:
  CHANGED, default and all 37 existing macros =same. Preprocess compare of its 153 landed includers (rows + tests): all same. Static
  asserts already line-pinned (FABLE_STATIC_ASSERT_AT).
- The only caller 0x006D8E30 (OnSerialise) already calls this PDB spelling (bound at 0x006D8AD0, witness 0x006D8E30; HEAD llvm-nm).
- TABLE_CHANGES: delete the two made-up CTCHeroExperience_Methods binders (0x006D8170 / 0x006D83B0, witness 0x006D8AD0); the PDB
  spellings are bound (witness 0x006D8980). No other landed object references them (retail callers' HEAD objects checked).
- T3_PULL: with hs2 landed first, these deletes retire both nf309 lines (0x006D8170, 0x006D83B0: "every stand-in binder ... 006d8ad0:NOTPDB
  006d8b00:NOTPDB").
- Gates (evidence/): no warnings; relsym 0; ppcheck same; pk_all head / new: no copies; no ??_7, vtgate2 GATE2 OK.
- EXPECTED_MOVES (after hs2): 0x006D8AD0, 0x006D8170, 0x006D83B0 split_fixable -> agree_pdb; alone (measured): 0x006D8AD0 only
  (EXPECTED_MOVES_ALONE.tsv). The two "after hs2" lines are derived: measured runs hs2 alone (2 moves) and vs+vl+hs2+hu in order (7 moves);
  0x006D8170 / 0x006D83B0 appear only in the combined run, so they fall to whichever of hs2 / hu lands second.
