# BEH64 run nCG (batch form, R56-2): new tier-1 0x00742710 ?Alloc@CModeCarryingGoodsStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (lands AFTER uCG)
- 31 bytes, the 0x007426F0 PlateStand Alloc form, on CModeStandBase directly (RTTI direct base). No header changed.
- TABLE_CHANGES (1): add ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z -> 0x0073FCE0, witness the Alloc (uCG's new self; a duplicate of u8G's
  replace target if u8G lands).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1; vtgate2 GATE2 OK (no vftable).
- pk_all (worktree and main HEAD bindings): EQ 0 / NEQ 0 / NOADDR 0. Tracker with uCG: no extra move.
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
