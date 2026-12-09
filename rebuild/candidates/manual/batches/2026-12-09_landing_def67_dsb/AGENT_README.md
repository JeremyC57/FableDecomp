# run dsb (agent DEF67, 2026-12-09): 0x00743D10 NCreatureMode::CModeDragonStrafeBurninate::Alloc (PRIORITY beh queue line)

HAND_TABLE_CHANGES is empty. TABLE_CHANGES: 1 delete + 1 add (witness 00743d10). No header change (existing opt-in macros of
engine/NCreatureMode_CModeDragonStrafeBurninate.h only), no test change, no relabel, no T3 line. 1 row. Independent of every other run.

| row | old self | new self | what |
|---|---|---|---|
| 0x00743D10 | `?Alloc@CModeDragonStrafeBurninate@@QAEPAUundefined@@XZ` | `?Alloc@CModeDragonStrafeBurninate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` | respell + re-port on the shared header: `return new CModeDragonStrafeBurninate(thing);` |

Grade: HEAD strict LEAF_MISMATCH -> new RELOCATION_MATCH PASS strict and non-strict. pk, postsim (0 holds), relsym, purity, passchk clean; land_check rest PASS.
Witness: 0 rows with a missing pair, 0 add lines.

## Names
- Self: Ego_r.pdb (0x00756B10) and FableWin.pdb both list the static fastcall
  `?Alloc@CModeDragonStrafeBurninate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z`. Two PDBs.
- Callee 0x00743990: the made-up `??0CModeDragonStrafeBurninate@@QAE@ABU0@@Z` binder line is deleted and the constructor's landed self
  `??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@@Z` is added for witness 00743d10.

## Tracker (main, fresh before)
00743990 split_fixable -> agree_pdb; 00743d10 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
