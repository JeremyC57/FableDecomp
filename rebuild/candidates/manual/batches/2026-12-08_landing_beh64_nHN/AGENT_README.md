# BEH64 run nHN (batch form, R56-2): new tier-1 0x00744250 ?Alloc@CModeHoverNormal@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (lands AFTER uHN)
- 31 bytes, the nM4 / 0x007426F0 shape: operator new(0x4C), null test, call the ctor 0x00744040 (uHN's PDB self). Class declared in the row on CModeHoverBase
  (declared on the containers-free CTCCreatureModeManager.h view); no header changed.
- TABLE_CHANGES (1): add ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z -> 0x00744040, witness the Alloc (uHN's new self).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN (logs/vland_strict.log). relocsym2 OK; objcheck9 bad 0 of 1; vtgate2 GATE2 OK (no vftable).
- pk_all (worktree and main HEAD bindings): EQ 0 / NEQ 0 / NOADDR 0. Tracker with uHN: no extra move (0x00744250 is agree_pdb by its binding).
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
