# NEW 0x0097A1B0 CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition: gates (full table in ../GATES.md)

Land it after ../UNITS/COVER (the owner port of 0x0097B3F0). The unit changes no header, so this row's object is the same with or without
the unit. The definer link and the tracker were taken with the unit applied.
- vland: non-strict RELOCATION_MATCH PASS; strict RELOCATION_MATCH PASS. 1143 bytes, default flags, catalog label as in CATALOG.tsv.
- Data order: MAX_JUMP_OUT_DISTANCE is declared first. In the object, MAX is at `.rdata` +0 and MIN at +4. The relocation at +0x335 goes to
  MIN and the one at +0x342 to MAX. This is retail's layout: MAX 1.2f at 0x01298860, MIN 0.8f at 0x01298864.
- Test: PASS (R-WFM4-1).
  - The row body is verbatim, with the row's own defines and includes (75 lines, identical).
  - The externals are instrumented stubs: GetFocalPos, GetPos, GetPhysicsMeshObject, GetPointIntersectionFromTo, the three
    AIAction_*, and the CCombatActionBase ctor and GetSoundPair. There are no stand-in classes.
  - It runs 86,400 cases over target / cover state, blocked masks, side, jump anims, distance, repeats, results and deaths.
  - Three mutations FAIL: drop `TimingCritical = false` on the death exit, swap the jump window, or widen the bisection tolerance.
- name_gate:
  - with DESCRIPTIVE.tsv: **PASS** (DEBT `?TWO_PI@@3NB`, DESC x2);
  - without it: FAIL (2), exactly `_MAX_JUMP_OUT_DISTANCE` and `_MIN_JUMP_OUT_DISTANCE`.
- Purity: genuine, row and test.
- pk_all `--leaf --addrs`: 6 EQ, 35 NOADDR, 0 NEQ. The leaf-referenced ctor is EQ at 0x0097B3F0.
- Definer link: with the unit, B adds 0. At HEAD, A adds 1 (the V1 blocker). The planted control C adds 1.
- Tracker: exactly the 2 EXPECTED_MOVES (0x01298860 / 0x01298864 -> agree_descriptive) and 0 new splits. 0x0097A1B0 stays agree_pdb
  (landed n -> y).
- T3_PULL.tsv: 14 lines that name relocation targets, all pull_and_restore. The row itself is in no line.
- Names:
  - self: Ego_r + FableWin.
  - every callee and global: a PDB spelling or a landed spelling (name_gate OK).
  - `?TWO_PI@@3NB`: DEBT (an old split, count unchanged).
  - two descriptive data names (DESCRIPTIVE.tsv, one source, R-WFM4-3).
