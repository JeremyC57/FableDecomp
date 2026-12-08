# BEH65 run nJF (batch form, R56-2): new tier-1 0x0073A2E0 ?Alloc@CModeJackOfBladesFlash@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (lands AFTER uJF)
- 34 bytes, the nM4 / 0x007426F0 shape: operator new(0x98), null test, call the ctor 0x008D7E60 (uJF's PDB self). Modelled on the shared
  engine/NCreatureMode_CModeJackOfBladesFlash.h through uJF's opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT (the same overlay file as uJF).
- TABLE_CHANGES (1): add ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z -> 0x008D7E60, witness the Alloc (uJF's new self; a dup of uJF's replace
  target with a second witness).
- New files (NEWFILES.tsv): rebuild/src/compiled/00/73/NCreatureModeCModeJackOfBladesFlash_Alloc_0073a2e0.cpp and its test. Catalog line in oracle form:
  $S/batch/BEH65_nJF_oracle.tsv (outside the run dir: it carries bytes).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN (logs/vland_strict.log). relocsym2 OK (relocs ctor + operator new, 0 copies);
  objcheck9 bad 0 of 1; vtgate2 GATE2 OK (no vftable).
- pk_all (main HEAD bindings and post-uJF+nJF tables): EQ 0 / NEQ 0 / NOADDR 0.
- Tracker with uJF (work/uJFn; logs/trksim_uJF_nJF.tsv): no extra move (0x0073A2E0 is agree_pdb by its binding at HEAD and after; the table line's target
  0x008D7E60 is already uJF's move; no vftable line).
- Witness with uJF (logs/witsim_uJF_nJF_*): 5 / 5 RELOCATION_MATCH, 0 rows miss a pair, control 6 / 6 (the new row was witnessed this time: catalog line
  supplied for both the catalog and build_candidates).
