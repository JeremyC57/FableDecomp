# BEH58 run nM4 (batch form, R56-2): 3 new tier-1 NCreatureMode Allocs on the respelt ctors (lands AFTER rM4)
| address | self (Ego_r + FableWin, bound) | size | ctor (rM4 self) | model |
|---|---|---|---|---|
| 0x0073A250 | ?Alloc@CModeScorpionKingTailPlunge@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z | 0xBC | 0x008D81F0 | class in the row on CModeStandBase.h (nM3 form) |
| 0x00743CC0 | ?Alloc@CModeDragonFlying@NCreatureMode@@... | 0x94 | 0x007437C0 | engine/NCreatureMode_CModeDragonFlying.h (declares all three already) |
| 0x00743F90 | ?Alloc@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@... | 0x9C | 0x00743BE0 | engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h + add-only `_ALLOC_DECLS` |
- Retail shape (each): push esi; push size; mov esi,ecx; call operator new; add esp,4; test; je; push esi; mov ecx,eax; call ctor; pop esi; ret; xor eax,eax; pop esi; ret.
- TABLE_CHANGES: 1 add, the IceTroll PDB ctor -> 0x00743BE0, witness the Alloc (rM4's new self; land rM4 first). Scorpion's is bound already (witness
  0x008C48A0); DragonFlying's comes with rM4 (witness 0x00743990).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 3 / 3, no WARN (logs/vland_strict.log). Relocation symbols: operator new + the PDB ctor only,
  no other defined symbol (logs/relocs.txt). objcheck9 bad 0 of 3. vtgate2 GATE2 OK (no vftable emitted). pk_all (--row-length): EQ 0 / NEQ 0 / NOADDR 0.
- hdrcheck2: the IceTroll header CHANGED, default=same and =same for every existing macro; includer proof 5 / 5 SAME.
- Link with rM4's 4 objects: no LNK2005 (logs/LINK_R52.txt).
- Tracker + witness on HEAD + rM4 + nM4 (logs/sim_M4): moves = rM4's 3 only; 7 / 7 RELOCATION_MATCH; control 6 / 6 reproduced, 0 NOT_REPRODUCED.
