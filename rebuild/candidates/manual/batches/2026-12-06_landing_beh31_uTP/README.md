# Landing BEH31 (2026-12-06): uTP (the last T3 nf437 row and SetUpdateMovementVectorThisFrame)

| record | rows | kind |
|---|---|---|
| this (uTP) | 0x0089B780 `CGameScriptInterface::EntityTeleportToPosition` onto the shared headers (four component lookups through CThing.h GetTC; the row-written FindTC / FindTCPick / GetComponents helpers gone; slot +0x7C is CTCPhysicsBase slot 31 ResetPosition, and five more local names corrected); 0x00661EA0 free stand-in -> `?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z` (Ego_r + FableWin; Ego_r order matches retail 0x00661E80 / EA0 / EC0 / ED0), new test printing its registered PassPattern; add-only opt-ins in CThingCreatureBase.h and CTCCarrying.h (declarations only); TABLE_CHANGES deletes `?SetAsGameStatePersisted@CTeleportThing@@QAEX_N@Z`; relabel | port x2 |

Coordinator checks: header bases unchanged since the agent's worktree (1447a89755); diffs add-only in new `#ifdef`s (hdrcheck2 all 119 macros
`=same`; includer proof 1,773 files, 0 differ); CTCCarrying.h is in neither lane's named set. Hand step: T3 nf437 family line closed before
pre (this run ports its last row; `T3_CLOSED.tsv`). land_check pre PASS; relabel after pre; land 2, 0 held. pk 0 NEQ; witness OK; derived
NF501 add `SetUpdateMovementVectorThisFrame` -> 0x00661EA0 (witness 0x0089B780) applied. Tracker exactly the 1 expected move (agree_pdb
33,641). No rulings were needed. The row / test basenames of 0x00661EA0 keep the old `CThing_SetAsGameStatePersisted_` stem.

## Open (`PRIORITY beh32`)
0x00834760: first the R522-7 in-place access rename of 0x006643C0 `?UpdateAction@CThingCreatureBase@@QAEXXZ` -> `IAEXXZ` (Ego_r 0x00542720 +
FableWin 0x01D93650) with its binders 0x0082FD90, 0x00834760, 0x006AD9D0 and the function holding call site 0x006645CF, then the port (plan
in agent HELD.tsv); nf305's three binders of 0x00661ED0; 0x0083C800 / 0x0083CA90; 0x0074BAA0; 0x00849700 / 0x00849380; the behaviour pool.
Lead (one source, not applied): 0x013B86D5 `?g_CombatStressTestEnabled@@3_NA` may be Ego_d `?GCombatStressTestDebug@NGlobalConsole@@3_NA`.

Worktree HEAD at hand-back 1447a89755; landed on c7b0be0b03.
