# NEW 0x00881C90 NScreenEffect::CScreenEffectPriorityStack::InsertScreenFilterEntry: gates (full table in ../GATES.md)

Grade it on top of ../UNITS/SFX (both of its units). Every line below was taken with both units applied: the DISP header overlay, and
a tracker / name_gate sandbox with both units.
- vland: non-strict RELOCATION_MATCH PASS; strict RELOCATION_MATCH PASS. 874 bytes, flags /Gr, catalog label from CATALOG.tsv.
  Graded after the wfr3 C02+C03 landing (evidence/final_regrade.txt).
- Test: PASS. The row body is verbatim over the engine headers; 288 behaviour cases; no stand-in classes (R-WFM4-1).
- name_gate:
  - at HEAD: FAIL (1), the 0x00883FD0 CKeySet split from binder 0x00881780;
  - with the units: **PASS** (evidence/g2_new.txt).
- Purity: genuine, row and test.
- pk_all `--leaf --addrs`: 17 EQ, 4 EQ_AMBIG (equal lengths), 94 NOADDR, 0 NEQ. Every leaf-referenced / reach-y copy is EQ (evidence).
- Definer link: B2 adds 0 (A2 adds 1 at HEAD, the V1 blocker; control C2 adds 1). See evidence/EXPECT.txt, A2/B2/C2.
- Tracker: with the units and this row, exactly the 3 DISP EXPECTED_MOVES and 0 new splits. 0x00881C90 itself stays agree_pdb
  (landed n -> y).
- T3_PULL.tsv: 4 lines naming the row's relocation targets (570, 571, 2796, 2833), all pull_and_restore.
- Names: self Ego_r 0x008C29F0 + FableWin 0x02A58D60. Every callee is a PDB or STL spelling (name_gate OK lines). DESCRIPTIVE.tsv is
  empty.
