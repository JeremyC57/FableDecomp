# BEH standbase run: CModeStandBase ctor respell (T3 nf314), 23 rows (2026-12-06, Account A)

Owner 0x00861E00 now defines the PDB spelling `??0CModeStandBase@@QAE@AAVCThing@@@Z` (both PDB name sets; was `CThing*`), and its 22
binders' row-local models call it by that name. Landed with land_check (pre / land / post): `checks/`.

- **pre:** screen, holds (claim done; the nf314 T3 line is removed in this commit because this run is the unit it asks for), RESULTS,
  stale (orig/ = HEAD, head payload fresh) all OK.
- **land:** 23 landed, 0 held; multi-target lines 22 -> 22.
- **tracker:** 0 status moves against the pre-landing base (0x00861E00 stays split, narrower: the old `CThing*` spelling is still bound
  through 0x00740340 until the mode units land). agree_pdb 33,291.
- **pk:** every `# leaf` names its self; 2 reach-only NEQ debts also NEQ at HEAD; 2 gained NOADDR copies, leafref n / reach n (R524-1:
  may land).
- **rename:** FAIL on 0x007412B0 / 0x008D8120 "symbol names differ under the map". Coordinator check: both objects' symbol lists are
  equal to HEAD's once the rename and the anonymous-namespace `?A0x` hash (build-path dependent, GOTCHAS 2026-11-24) are normalised;
  both regrade RELOCATION_MATCH PASS. False positive of the gate (it does not fold the `?A0x` hash).
- **witness:** 0 of 23 rows with a missing pair; control 17 of 17 reproduced; derived add file misses 0.
- No TABLE_CHANGES, no relabel. The CTCCreatureModeManager::CModeBase half (0x0073EAC0, T3 nf298) is held: its owner port grades
  strict, but its 15 binders need ports first (agent BEH, runs/standbase README).
