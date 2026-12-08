# T1B12 b1: 0x00F1CCE0 NScript::CQ_ArenaScript::CrowdChecker (new row, 8068 B)

Oracle `T1B12_b1` ($S/batch/T1B12_b1_oracle.tsv), prefix T1B12_, run name b1. Independent of every other batch; no header touched; no
TABLE_CHANGES line; EXPECTED_MOVES `- -> agree_pdb` (two-PDB leaf, bound at HEAD by the witness 0x00F0FB70). Not in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00f1cce0_TEST PASS`), no WARN (vland.log).
  relsym 0 problems (logs/RELSYM.txt); ppcheck same for source and test against $W and the main checkout (logs/PPCHECK.txt).
- Form: generated-script form; four generated FOR guards `if (false) {} else for` (endless loop and the three `for` loops). Guard search
  (draft variants in $A/src/f1cce0/): none 7636, endless loop only 7704, + threshold loop 7684, + threshold and audience loops EQ, all four EQ
  (the row). The remaining residue without the inner guards was the ~CTimer per-site inline split (retail calls 0x00CD4470 at the threshold
  / audience exits).
- Inline device: CTimer::operator= FABLE_FORCEINLINE in the row (the landed 0x00E83D50 form), `// Inline-budget:` marker; a plain inline
  operator= calls the COMDAT at `loopTimer = 5` (logged in NOTES.md).
- Per-TU opt-in (existing macro, no header change): FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE (retail calls vector<unsigned long>(size_type)
  0x00A96100; declaration only, no copy emitted).
- Pick-any: pk_all 7 EQ / 0 NEQ / 32 NOADDR, pickany_vs_retail 6 EQ / 0 NEQ (logs/pk_00f1cce0.tsv, logs/pvr_00f1cce0.txt).
  The gained ??_GCScriptThing@@UAEPAXI@Z copy is symeq c147841e7212 to the landed objects 0x00D20A40 / 0x00E16E00 / 0x00DC4600 in
  $S/wine/landverify (logs/SYMEQ.txt).
- Inferred (DEBT): the four guards; `sound = 0` before the exit thing; the -1 locals; MsgIsHitBy("").
- reloc_bindings: added 0, deleted 0, respelt 0.
