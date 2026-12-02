# wfm4 landing (2026-12-02): unit SCRIPTS, new rows 0x00E70460 and 0x00EBE620

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/SCRIPTS/`.

- 0x00E70460 `?Main@CDF_BeEvil@CV_DemonDoorsScript@NScript@@EAEXXZ` and 0x00EBE620 `?Main@CVO_Woman@CV_OracleScript@NScript@@EAEXXZ`
  (PDB names), no flags: RELOCATION_MATCH strict and non-strict, test PASS.
- Their wfm2 hold (F-M2P2-7: the tests modelled CScriptThing, TRetVoid, CPredicateBase and CIsThingAlive locally and pasted old draft
  text) is closed by R-WFM4-1: the new tests paste the row verbatim and drive it through a fake CGameScriptInterfaceBase table and
  instrumented stubs on the shared headers (00d89710 pattern).
- Tracker: both rows None -> agree_pdb (agree_pdb 32,892).
- Debt (carried from wfm2): opt-in defines left from the removed sibling-script bodies (all still read by some header); two pick-any
  pairs beside NoDuplicates owners 0x00CBE0B3 / 0x006E7B60 that HEAD already carries (R-WFM2-DUP); 0x00EBE620's `// Inline-budget:`
  marker sits at its pragma site rather than the header line.
- Verifier: landable, may_land both; notes only.
