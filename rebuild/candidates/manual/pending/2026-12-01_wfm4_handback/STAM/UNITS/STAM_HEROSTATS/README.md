# UNITS/STAM_HEROSTATS: 0x0057A939 CTCHeroStats::GetStartingMaxStamina (WM4STAM, 2026-12-02) - READY, lands alone

Port of the landed row onto the engine headers (engine/CTCHeroStats.h, CGameDefinitionManager.h, CDefPointer.h, CHeroStatsDef.h,
existing opt-ins only; no header change). The self is respelled from the stand-in `?GetStartingMaxStamina@CTCHeroStats_Retail@@QBEJXZ`
to the Ego_r + FableWin name `?GetStartingMaxStamina@CTCHeroStats@@QBEJXZ`, the spelling NEW 0x0064CCB3 binds (R-WFM4-2). It does not
depend on R-WM4STAM-1 or on held_route/STAM.

Gates (current HEAD, 04:26-04:33Z, after the wfm4-AUDIO landing; no landing marker during them):
- vland HEAD v new: both RELOCATION_MATCH PASS non-strict; the port also strict PASS, with the new test.
- Leaf: raw-equal to HEAD's object, 41 bytes, the one relocation (GetDefinitionManager 0x006869D0) unchanged; `.drectve` equal
  (evidence/leaf_compare_head_v_unit.txt).
- Test (tests/0057a939_test.cpp): row text verbatim on the headers, derived TestHeroStatsDef receiver (slot-1 Delete recorded), stubbed
  GetDefinitionManager recording its receiver; 5 cases; 4 body mutations all fail (evidence/0057a939_test_mutations.txt).
- Purity genuine. name_gate HEAD FAIL (7) -> PASS (evidence/name_gate_*).
- pk_all `--leaf`: 1 EQ (vector<long>::operator[] const at 0x0040F220, reach b), 8 NOADDR n,n; 0 NEQ (evidence/pk_0057a939_unit.tsv).
- Definer link: no landed row defines any external symbol of the object; run F adds 0, planted control G finds the second copy
  (evidence/link_expect_and_results.txt).
- Table: the relocation pair is already bound (witness 0x0056FDC3); no TABLE_CHANGES. Old spelling: emitted by no other landed object,
  no table line; mentioned only in a comment of 0x0057A90B.
- Tracker (run 3, this unit alone): only 0x0057A939 standin -> agree_pdb; 0 new splits (EXPECTED_MOVES.tsv, evidence/tracker_*).
- Round 2 regrade (05:09Z, current HEAD, no landing marker), with FABLE_HDR_OVERLAY = UNITS/STAM's headers (the tree after land_all):
  - vland non-strict and strict: RELOCATION_MATCH PASS (work/probe/gs3);
  - the object is identical to the one without the overlay.
- T3: nf378 line 2904 (the port this line asks for) is answered: `close`.
