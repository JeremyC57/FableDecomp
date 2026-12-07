# Landing BEH37 (2026-12-07): uVE (VersusEnemyBase::OnActivate), uDT (Detach / ClearAttachments access unit), uWC (WaspQueenDie::Clone); uSK held

| record | rows | kind |
|---|---|---|
| this (uVE) | 0x00962A90 CAIStateGroup_VersusEnemyBase::OnActivate full port, binding `?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z`; add-only CAIStateGroup_VersusEnemyBase.h `_ONACTIVATE`; deletes the row-local pointer form (the only one of 23 retail callers that used it) | port |
| `..._beh37_uDT` | 0x006E0DE0 ported and respelt from the `_Forward` stand-in to `?Detach@CTCDParticleEmitter@@QAEXXZ` (CTCDParticleEmitter.h FULL branch; relabel); 0x006E0AF0 self to the protected `?ClearAttachments@CTCDParticleEmitter@@IAEXXZ` and its callers 0x006E0BE0 / 0x006E0DB0 / 0x006E13E0 in place; 0x008B8F30's callee renamed in place to Detach (left unbound by landing beh36 uOB); one replace QAE -> IAE | port x1 + rename x5 |
| `..._beh37_uWC` | 0x008C5E90 ported and respelt to `?Clone@CCreatureAction_WaspQueenDie@@UBEPAVCCreatureActionBase@@XZ` on the landed 0x008C52C0 preamble | port |

## Rulings
1. **T3 nf308 (0x006E0BE0, binder 0x008F7BD0) set aside** for pre / land and restored unchanged: uDT changes only that row's ClearAttachments
   call, not its self (landing beh32 ruling 1). Stays open.
2. **uSK held** (0x00669230 SetKiller + its caller 0x00663F50 OnDie): the caller needs a parameter-type change (`CThing*` -> `const
   CThingCreatureBase*`) on a row-local declaration, which landing beh32 ruling 2 does not allow in place. Both rows land together with the
   OnDie full port; the run is kept in `held_uSK/` (`PRIORITY beh38`).
3. **uWC vtgate2 slot 43 accepted as debt** (as landing beh36 uOB ruling 1): the 0x00857D10 self is a stand-in; slot 11 was wrong only
   against HEAD's stand-in self, which this run respells.
4. **0x00857D10:** port onto the PDB callee spelling (FableWin `_List_const_iterator` FirstToFinish `for_each`, 0x0282EE40); HEAD's functor
   `CGetActiveStrikeEventThatContainsFrame` is in no PDB set and no row-local stand-in functor is to be kept (`PRIORITY beh38`).

## Coordinator checks
Header base unchanged since the agent's worktree (c65cb496ac); hdrcheck2 `=same`, includer proof 8 / 8 (uVE). land_check pre PASS x3; land
1 + 6 + 1, 0 held. pk PASS x3: uDT's three NEQ lines (0x006E0BE0 GetSubDef leaf RN564-2, SetAlwaysUpdate; 0x006E13E0 CRightHandedSet ctor) are
NEQ in HEAD's objects too (evidence/PK_head_inplace.tsv). Witness OK x3; uWC derived 2 slot lines, slotscreen kept none. Tracker exactly the 4
expected moves (0x006EDC50, 0x006E0AF0, 0x006E0DE0, 0x008C5E90 to agree_pdb); agree_pdb 33,708.

## Open (`PRIORITY beh38`)
0x00857D10 (ruling 4); the SetKiller + OnDie unit; the 0x0097DA40 unit and 0x00859A20 callers; 0x009212C0 / 0x0093D180 full ports;
0x008FD010 (CAIBrain +0x05 unnamed); the 0x013B86D5 lead; the behaviour pool.
