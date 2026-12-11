# C32X run o7: Codex row 0x007D00F0 CTCTavernGameShoveHaPenny::FrameUpdate (unit OWN:007d1260; lands after runs/o7own and runs/gdown)

The source is Codex pass 32's row source, unchanged.

The test is new: `tests/` holds a linked behaviour test written by C32X, because Codex supplied none.
- It defines FABLE_TEST_LINK_SUBJECT and uses the row's define / include prelude, so it links the row object (hostmodel: links-row).
- The out-of-line callees are recording models. The base FrameUpdate, HideMesh / PositionMesh, UpdateCoins / AtRest / UpdateCoinSounds /
  UpdateMeshes / AddNewCoin, CalcScores, PlaySoundW, SetState / SetStateAfterOK / GetText and GetPDefFromGlobalIndex are all modelled, and
  slot 14 of the def's vtable is the sub-def lookup.
- 6912 cases cover the not-played early return, each arrow arm, the WATCH_COINS physics loop (5 steps at 1/FPS/5), the score-change
  sound, the last-round win/lose dialogue against the next-coin path, the quit-mid-game sound stop, UpdateMeshes, and the release of both
  sub-defs.
- Mutation check: with the def's Rounds changed, the test fails.

## Gates
- RELOCATION_MATCH strict and plain; test PASS (links-row); no warnings. Purity genuine / genuine. PDB sets: egor, fablewin.
- The row was graded in a sandbox holding runs/o7own's 0x007D1260 source (tools/mkrun_sbx.sh).
- **pk (landing form):** 4 EQ / 39 NOADDR. Gained-copy check: 0 holds (evidence/GAINED.txt).
- objcheck9: 0 bad.
- **Link:**
  - 0 duplicates against the run's definers, every definer compiled.
  - Full-definer link with runs/o7own (evidence/LINK_o7.txt): the seven copies of GetSubDef<CTavernGameShoveHaPennyDef> are
    selection 2 and identical: 0 duplicates.
  - The GetSubDef<CTavernGameDef> / CDefPointer<const CTavernGameDef> copies are selection 2, the same as the landed 0x005ED4A0 /
    0x005ECF70 / 0x005ED330 rows.
  - Refreshed after OWN:005ed4a0 (runs/gdown): the four CTCTavernGame rows that defined GetSubDef<CTavernGameDef> strongly now emit
    the pick-any copy. The full-definer link over both getters' definers (25 objects) has 0 duplicates. DEBT.tsv is header only.
- TABLE_CHANGES: 1 add, the CalcScores relocation 0x007CF860, which has no binding at HEAD.
- gates split_pairs `?CalcScores@CTCTavernGameShoveHaPenny@@QAEXXZ@007cf860<>CalcScores`: the landed 0x007CF860 row has the short
  leaf `CalcScores`. No name fix: the PDB spelling is the table symbol, and the sim shows 0 new splits.
- Tracker (own increment): 0x007D00F0 `-` -> agree_pdb; 0 new splits.
- T3_PORT_QUEUE (case-insensitive): no line.

## Landing order
o7own (landed), then gdown, then o7. gdef is independent (no symbol of this row).
