# Landing def67_dsb (2026-12-09): 0x00743D10 is CModeDragonStrafeBurninate::Alloc

Agent DEF67 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF67.md`), coordinator account A. Agent README: AGENT_README.md.

- Self respell: the made-up `?Alloc@CModeDragonStrafeBurninate@@QAEPAUundefined@@XZ` ->
  `?Alloc@CModeDragonStrafeBurninate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` (Ego_r + FableWin);
  strict LEAF_MISMATCH -> RELOCATION_MATCH PASS.
- Table: 1 delete (made-up copy-ctor binder `??0CModeDragonStrafeBurninate@@QAE@ABU0@@Z` at 0x00743990) + 1 add (the ctor's PDB self).
- No header, T3 or descriptive change.
- Gates: pre PASS; lander 1 landed, 0 held; multi-target 21 -> 21; tracker exactly the 2 expected moves (00743990, 00743d10: split_fixable ->
  agree_pdb; agree_pdb 34,328); pk --leaf OK (0 NEQ); re-witness 1 of 1, control 1 of 1; post PASS.
