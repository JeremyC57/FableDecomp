# BEH57 run nS3 (batch form, R56-2): 2 new tier-1 Allocs on header-less level scripts, classes declared in the rows (lands AFTER rS2)
| address | self (Ego_r + FableWin, bound, witness 0x00CD52D0) | ctor (rS2 self) | model |
|---|---|---|---|
| 0x00D84AF0 | ?Alloc@CQ_HeroSoulsMotherScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | 0x00D83400 (Ego_r + FableWin) | in the row |
| 0x00EA8690 | ?Alloc@CV_MazeResearchScript@NScript@@... | 0x00EA76E0 (FableWin, one PDB) | in the row |
- Model: no class header, so each class is declared in its row (BRIEF_COMMON header-less form) on the shared CLevelScriptBase.h: Ego_r
  layouts at retail offsets (PDB - 0x14, -4 after the 12-byte STLport map; sizeof 0x6c / 0x64 = the operator new sizes), base
  CLevelScriptBase<CQ_SunnyvaleMasterData> (as all 56 sibling CQ_ / CV_ headers), ctor + Alloc declared, stlport/fable_map.h included (not
  edited). A first draft put them in NEW headers; dropped, because a new engine/<Class>.h makes the landed ctor rows 0x00D83400 / 0x00EA76E0
  (row-local models) read SHARED_HEADER_AVAILABLE / HEADER_POLICY under strict headers.
- TABLE_CHANGES: 2 adds, the PDB ctor -> its address, witness = the Alloc (= rS2's new self; land rS2 first).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 2 / 2. Relocation symbols: operator new and the PDB ctor only. objcheck9: bad 0
  of 2. vtgate2: GATE2 OK (no vftable). pk_all (--row-length): EQ 0 / NEQ 0 / NOADDR 0 (the object defines only the Alloc).
- No header touched. Link with the 6 rS2 objects: 0 LNK2005 (logs/LINK_R52.txt).
- Tracker + witness simulated on HEAD + rS2 + nS2 + nS3 (logs/sim_rS2_nS2_nS3/): moves = rS2's 6 only, multi-target 22 -> 22; witness 12 / 12
  RELOCATION_MATCH, control 8 / 8 reproduced (nS2's 4 + nS3's 2 adds included), 0 NOT_REPRODUCED; missing pairs only rS2's ctor-row ??_7 (HEAD gap).
