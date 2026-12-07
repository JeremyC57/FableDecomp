# BEH60 run rW1 (land_scripted): CAIStateGroup_WorkAtSchool slot 3 to its PDB spelling (unblocks nW1 0x00902466 / 0x0090248A)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x009429C0 | ?InitCreaturePosition@CAIStateGroup_WorkAtSchool@@QAEJXZ (access, long) | ?InitCreaturePosition@CAIStateGroup_WorkAtSchool@@MAE_NXZ | 2 vftable dwords (WorkAtSchool 0x0128BC08 / TellStory 0x0128BC44 slot 3) |
- Narrow respell (R57-3): the row-local class declares it protected virtual bool (its row-local polymorphic base already has the vptr; no member moves). The bool result is
  the int-valued `&&` returned directly (retail `mov eax,1` / shared `xor eax,eax`); the creature is read once after IsRunnable through a comma operand (a second
  `PBrain->Creature` read reloads after GetPItem, a 15-line DIFF). Object byte- and relocation-identical to HEAD's but the self (objsec ALL_EQ).
- Census: the old self only in self_symbols.tsv. Retail callers: none (the two vftable dwords). TABLE_CHANGES: none. T3: no line names 0x009429C0.
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS. Strict headers: HEADER_POLICY, as HEAD (the row-local models, unchanged).
- pk_all: NEQ 1 (?GetPItem@?$CIntelligentPointer@VCThingBuilding@@ 0x00A01B50), the same at HEAD. vtgate2: GATE2 OK.
- Tracker: 1 move rtti_identified -> agree_pdb. Witness with nW1 (logs/sim_W1): 3 / 3 RELOCATION_MATCH, 0 missing pairs.
- land_check pre: no-claim copy PASSES; the stock one stops at the claim line.
