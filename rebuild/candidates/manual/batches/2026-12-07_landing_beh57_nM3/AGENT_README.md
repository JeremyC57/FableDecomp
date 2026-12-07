# BEH57 run nM3 (batch form, R56-2): 3 new tier-1 NCreatureMode Allocs on the respelt ctors (lands AFTER rM3)
| address | self (Ego_r + FableWin, bound) | size | ctor (rM3 self) | base (shared header) |
|---|---|---|---|---|
| 0x00742730 | ?Alloc@CModeCrouch@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z | 0x34 | 0x0073FDB0 | CTCCreatureModeManager::CModeBase |
| 0x00742850 | ?Alloc@CModeJackOfBladesFloat@NCreatureMode@@... | 0x84 | 0x00740340 | CModeStandBase |
| 0x007430A0 | ?Alloc@CModeIntangible@NCreatureMode@@... (ctor called with (thing, 0)) | 0x44 | 0x00741DB0 | CModeDragonBase |
- Form: the landed CModeSad::Alloc 0x00742530 (no class header exists for these three): the class declared in the row on its shared base header,
  ctor declared (out of line), GetType declared (Ego_r + FableWin ?GetType@<C>@NCreatureMode@@UBEKXZ; the base's pure virtual), padding to the
  operator new size. Tests: the CModeSad test form, sizes adjusted.
- TABLE_CHANGES: 3 adds, the PDB ctor -> its address, witness = the Alloc (= rM3's new selves; land rM3 first).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 3 / 3. Relocation symbols: operator new + the PDB ctor only. objcheck9 bad 0 of 3.
  vtgate2 GATE2 OK (no vftable emitted). pk_all (--row-length): EQ 0 / NEQ 0 / NOADDR 0 (the object defines only the Alloc).
- Link with the 3 rM3 objects: 0 LNK2005 (logs/LINK_R52.txt). No header touched.
- Tracker + witness on HEAD + rM3 + nM3 (logs/sim_rM3_nM3): moves = rM3's 3 only; multi-target 22 -> 22; 6 / 6 RELOCATION_MATCH, control 9 / 9
  reproduced, 0 NOT_REPRODUCED, 0 rows miss a pair; 8 derived slot lines = the ctor rows' local `?v00@..` stand-ins, not applied.
