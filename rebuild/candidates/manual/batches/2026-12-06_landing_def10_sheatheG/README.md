# Landing DEF10 (2026-12-06): sheatheG (the SheatheItemToInventory deleting destructor with its owners) and gsr (0x006F5700)

| record | rows | kind |
|---|---|---|
| this | owners 0x0069EF80 / 0x0069FFD0 gain an anonymous-namespace `DestroyOne` that instantiates the implicit dtor (the landed 0x0048C950 form), so their `??_G` copy is retail's 27-instruction one; 0x006A08F0 `??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z` (Ego_d) as an Option S thin row of 0x0069FFD0 | emitter added (owners), port (thin row); closes route4-identity 0x006A08F0 |
| `..._def10_gsr` | 0x006F5700 `?IsUsingAnimationMovement@CCombatAction_GenericStrikeResponseBase@@MBE_NXZ` (Ego_r + FableWin) on an add-only opt-in; table delete of `?virtual_tgt@GS@@QAEDXZ` | port; closes nf324 0x006F5700; 0x008562F0 loses its second name |

Coordinator checks: land_check pre PASS x2 at HEAD 4cd9a5c399; land 4, 0 held; tracker over the round exactly the 3 expected moves
(0x006A08F0, 0x006F5700, 0x008562F0 to agree_pdb; agree_pdb 33,447); pk 0 NEQ; witness OK. gsr's header is add-only and unchanged at HEAD
since the agent's base; its 18 landed includers preprocess identically. Slot reader: sheatheG's Clone line and gsr's hand line
(`?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ` -> 0x008562F0, R495-2) applied; the `??_E` line is the weak alias (not applied).
- **Ruling 5's condition checked by the coordinator:** all 59 landed sources that name CCreatureAction_SheatheItemToInventory were compiled;
  only the two owner objects define `??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z` at HEAD (both the 14-instruction copy, symeq.py),
  and this unit turns both into the 27-instruction one, so no landed object keeps a short copy once 0x006A08F0 carries the name.

## Rulings on RULINGS_NEEDED.tsv
1. **0x00857D10: (a) hold** until its callee 0x0085A960 (`std::for_each`, three stand-in spellings) has one ruled spelling; do not add a
   fourth name and do not keep STLport-internal iterators locally.
2. **pdcbG (0x004303F0 `??_GCParentDefClassBase@@UAEPAXI@Z`): land as a unit** with the two NUISystem::CUIDef ctors 0x0062FE60 / 0x006303C0
   moved to the `FABLE_RETAIL_CPARENTDEFCLASSBASE` branch (the R1 implicit dtor), if their own bytes still match; their short out-of-line copy
   is the NF532-4 blocker (the other 7 emitters are identical, symeq.py). Next def-lane agent.
- 0x0062D190 stays held (one register, `al` v `dl`; 30 spellings tried across DEF9 / DEF10).
