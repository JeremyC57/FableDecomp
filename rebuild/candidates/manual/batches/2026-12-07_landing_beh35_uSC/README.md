# Landing BEH35 (2026-12-07): uSC (SetCurrentAction unit), uMB (IsAbleToStrafe callers, T3 nf296 closed), uEV (CEventSoldItem / CEventReceivedItem family)

| record | rows | kind |
|---|---|---|
| this (uSC) | 0x006644F0 CThingCreatureBase::SetCurrentAction full port on CCreatureActionBase.h (granted) and CThingCreatureBase.h / CTCCombat.h opt-ins; callees respelt: 0x00669280 SetPPreceedingAnimationEntry, 0x007332A0 `CTCCombat::SetPossibleQueuedAction(const CCreatureActionBase&)`, 0x00661F20 `CThingCreatureBase::HasQueuedActions` | port x4 |
| `..._beh35_uMB` | 0x0093E5E0 / 0x0096EE90 ported to bind `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (CAIStateGroup_MeleeCombatNearby2.h, NCreatureMode.h opt-ins); 0x0093D140 ported with the PDB protected access; 0x0093D180 respelt in place (access + const, non-strict headers as HEAD); 2 replaces; 3 rewitness lines (HAND); T3 nf296 0x006621a0 unit-4 line closed (`T3_CLOSED.tsv`) | port x3 + rename x1 |
| `..._beh35_uEV` | 0x00811040 / 0x00810FE0 virtual dtors (`UAE`), 0x00811E90 / 0x00811E70 `??_G` thin rows, 0x0084AE80 CEventReceivedItem ctor (BEH34's uES recipe; NEntityEvents_CEventReceivedItem.h add-only) | port x5 |

## Rulings
1. **T3 nf310 line (0x006644F0, binder 0x008C2810) set aside** for pre / land and restored unchanged (landing beh32 ruling 1): the port does
   not change the row's own spelling. Stays open; the binder lead 0x00858CC0 keeps 0x006644F0 split_fixable (`PRIORITY beh36`).
2. **T3 nf296 unit-4 line closed**: this run is that port.
3. **0x0093D180 in place accepted**: access + const are qualifiers under R522-7; its full port is debt (`PRIORITY beh36`).
4. **uEV `??_GCEventBase` copy waived** as landing beh34 ruling 1: symeq c25e82a3fbc6 in all five objects, identical to the copies landed
   0x00669300 and 0x0084AF30 emit.
5. **CTCCombat.h and NEntityEvents_CEventReceivedItem.h** (in neither lane's set; add-only, includer proofs SAME) join the BEH set.

## Coordinator checks
Header bases unchanged since the agent's worktree (cc5594500d; DEF28 touched only NUISystem headers). hdrcheck2 `=same`; includer proofs
2,530 (uSC), 435 (uMB), 1 (uEV) SAME. land_check pre PASS x3; land 4 + 4 + 5, 0 held. uMB's first land was refused (its three rewitness lines
are witnessed by 0x0095B280 / 0x009212C0, outside the run); they moved to HAND_TABLE_CHANGES.tsv and were applied by hand. pk PASS x3 (no NEQ).
Witness OK x3; uEV derived 2 hand + 2 screened slot lines, `??_E` skipped, 3 applied. Tracker exactly the 10 expected moves before and after the
derived lines (agree_pdb 33,688).

## Open (`PRIORITY beh36`)
0x00858CC0 (moves 0x006644F0); 0x0095B280 / 0x009212C0 binders; 0x00669230 SetKiller (verify); 0x008FD010 IsStopping return type; 0x0093D180
full port; the 0x013B86D5 lead; the behaviour pool (61 rows).
