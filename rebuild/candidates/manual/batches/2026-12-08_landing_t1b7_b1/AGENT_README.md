# T1B7 b1: 0x00ED2BB0 NScript::CV_SingingStonesScript::WatchForCompleteTune (new row, 1984 B)

Oracle `T1B7_b1` ($S/batch/T1B7_b1_oracle.tsv), prefix T1B7_, run name b1. Independent of b3 and of every run. Not in UNMATCHED_ROWS.tsv.
- Strict grade (STRICT_HEADERS + STRICT_LEAF, overlay HEADERS/): RELOCATION_MATCH, test PASS (`00ed2bb0_TEST PASS`), EQ 1984 / 1984, no WARN.
- Identity: Ego_r + FableWin `?WatchForCompleteTune@CV_SingingStonesScript@NScript@@QAEXXZ` (two PDB sets), bound at 0x00ED2BB0 (witness
  Main 0x00ED10A0). EXPECTED_MOVES none -> agree_pdb.
- relsym: 0 problems (every callee bound: ~vector<CScriptThing> 0x008AC970 and erase 0x008AC9D0 through FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
  / ERASE_RANGE_OUTOFLINE, KillAllThingsInVector 0x00CBED82, operator+= 0x0099F100, ~CCountedPointer<MovieBase> 0x006E7AB0 declared-only).
  TABLE_CHANGES: none.
- Header: engine/CV_SingingStonesScript.h, add-only opt-in FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORCOMPLETETUNE (declaration only;
  HEADERS_TOUCHED.txt: hdrcheck2 default=same and =same for every existing macro; ppid 4 landed includers, 0 differ).
- Scaffolding (DEBT): three `#pragma inline_depth(0)` regions (the landed 0x00D73F40 / 0x00D33280 / 0x00D32630 device): the rude block's
  balverine-loop scope end and movie-body scope end, and the winner's wait loop. They put VC7.1's ~CScriptThing per-site split where retail
  has it (called at those sites, expanded at the other movie block) and with it retail's stack packing. Probes in probes/RESULTS.tsv
  (7 logged shapes before it: 2152 / 2184 / 2100 / 2056 / 2016 / 2080 v 1984).
- Pick-any (2026-11-21 / 11-24, logs/PKPROOF.txt, pk_all_00ed2bb0.tsv, pickany_vs_retail.txt): one NEQ copy,
  ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 v 66 at 0x006E7B80), not leaf-referenced, bound at HEAD, symeq 7e8ec4a9cd4b = HEAD
  copies of 0x00D321C0 / 0x00D32630 / 0x00D62480 / 0x00D6D670 / 0x00D8BCD0, select-any 25; every other copy EQ under both checkers;
  copy-EQ texts move the leaf (pD 2072, pO 1932, pM 2072); `// Pick-any:` note in the row; T3_PROPOSED.tsv adds 0x00ED2BB0 to nf340.
- Lua port (refs/script_recovery/.../SingingStones.lua) used only as a structure hint; the source follows the retail bytes.
