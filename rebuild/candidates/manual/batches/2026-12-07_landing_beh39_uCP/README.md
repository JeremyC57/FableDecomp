# Landing BEH39 (2026-12-07): uCP (AIAction_CombatPerformActionAndWait) and three pool batches (four new Alloc rows)

| record | rows | kind |
|---|---|---|
| this (uCP) | 0x0097DA40 ported onto the shared headers (campfire_types.h CBRAINOUTPUT_ONLY, CAIBrain.h, CAIStateGroupBase.h `_COMBATPERFORMACTION`, CThingCreatureBase.h, CCreatureActionBase.h; no header edit) and respelt to `?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z` (Ego_r 0x00848800 + FableWin 0x028923F0); ahead of its six made-up binders (landing beh38 ruling 3), so it stays split_fixable | port |
| `..._beh39_pP1` | new rows 0x0090279B CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc, 0x00902A0E CAIStateGroup_HoverHornetQueenTakeDamage::Alloc | new x2 |
| `..._beh39_pP2` | new row 0x008FFE58 CAIStateGroup_ThrowLogsOnFire::Alloc; add-only CAIStateGroup_ThrowLogsOnFire.h `_R1_DECLS`, CAIStateGroup_MoveGoodsBase.h `_ALLOC_DECLS` (the user-declared base ctor 0x008FDA5D; Cleanup public as both PDBs and the landed self have it) | new |
| `..._beh39_pP3` | new row 0x00902E75 CAIStateGroup_VersusRockTroll::Alloc; add-only CAIStateGroup_VersusRockTroll.h `_R1_DECLS` (slot 11 IsRunnable + Alloc) | new |

## Rulings
1. **The pool runs land by the new-row recipe** (land_check pre cannot run without a HEAD source): oracle from the exe, fixmove, keypayload,
   `vland --land`, self_symbols lines, bindings multi-check, objcheck9.
2. **The CAIStateGroup_MoveGoodsBase ctor is user-declared:** its landed body stores -1 and false, which no implicit ctor does, and both PDBs
   name it (no R1_CTOR_FLAGS line for the class).
3. **The for_each iterator models** (Dinkumware `std::_List_val` / `_List_const_iterator`, now row-local in 0x00857D10) move to a new shared
   header in the BEH set when the next row needs them (BEH40, the for_each family).

## Coordinator checks
Header bases unchanged since the agent's worktree (acb91ad9af); hdrcheck2 `=same`; includer proofs 9 / 9 (pP2), 1 / 1 (pP3). uCP: land_check pre
PASS, land 1, pk 0 NEQ, witness OK. Pool: the four rows were outside the repo manifest (the worktree carries raw 6-column pool lines), so four
manifest lines were added in the landed pool format (as 0x00902318), then `vland --land`: RELOCATION_MATCH PASS x4; self_symbols lines added;
objcheck9 0 bad x3; bindings multi-check unchanged from HEAD (6 lines); agent pk_all NEQ 0 on all four. Tracker exactly the 0 expected moves
(new rows do not move a tracked status); agree_pdb 33,711.

## Open (`PRIORITY beh40`)
The 0x0097DA40 binders and 0x00859A20 callers; the for_each family on a shared header; the SetKiller + OnDie unit; the pool (57 rows; held:
0x009032BC NF532-4, 0x008FEE09 / 0x008FEE49 behind slot 0x0090CB80, 0x00902777 behind 0x00953FE0, 0x00902D95 behind 0x00939060, 0x00902180 /
0x00902C83 behind a virtual base model); 0x009212C0 / 0x0093D180 full ports; 0x008FD010.
