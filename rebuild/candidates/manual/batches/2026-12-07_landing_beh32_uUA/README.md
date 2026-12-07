# Landing BEH32 (2026-12-07): uUA (UpdateAction access unit), uCM (T3 nf305 binders), uSW (CThingSwitch ports)

| record | rows | kind |
|---|---|---|
| this (uUA) | 0x006643C0 self `QAE` -> `?UpdateAction@CThingCreatureBase@@IAEXXZ` (Ego_r 0x00542720 + FableWin 0x01D93650, protected) with its binders 0x0082FD90 / 0x006AD9D0 / 0x006644F0 (R522-7 access-only, grade = HEAD); 0x00834760 CThingAICreature::WorldUpdate ported (GetWorld + CWorld slot 8, deletes the made-up GetCamera binder of 0x004C7AA0); 0x006A4D10 stand-in -> `?PeekLastPos@CThingPhysical@@QBEABVC3DVector@@XZ` (Ego_r + FableWin; new test, relabel); add-only opt-ins CThingCreatureBase.h `_UPDATEACTION`, CThingAICreature.h `_WORLDUPDATE`, CThingPhysical.h `_PEEKLASTPOS` | rename x4 + port x1 + respell x1 |
| `..._beh32_uCM` | 0x008B0610 port + self respell to `?IsZoneValid@CCombatSequenceBase@@QBE_NXZ`; 0x00856B10 made-up `?Dest_val@@YIXPAX@Z` -> `?GetCombatManager@CCombatActionBase@@IAEAAVCCombatManager@@XZ` (both PDB sets); two made-up 0x00661ED0 binder lines deleted | port x2 |
| `..._beh32_uSW` | 0x0083C800 / 0x0083CA90 ported onto CThingSwitch.h with existing opt-ins (pays BEH29 uSB's R522-7 debt) | port x2 |

## Rulings
1. **nf310 line 1016 on 0x006644F0: skip granted.** The line holds 0x006644F0's own spelling until binder 0x008C2810 is ported; uUA changes
   only 0x006644F0's UpdateAction call relocation, not its self. The coordinator set the line aside for pre / land and restored it unchanged.
   The line stays open.
2. **nf305 / 0x0093E2D0: held.** Its change moves GetCombatManager from the row-local CThing to a row-local CThingCreatureBase and turns the
   pointer return into a reference, with a reinterpret_cast at the call. That is a model shape change, which R522-7 (name / access /
   qualifiers only) does not cover; the T3 line asks for a port. The agent's fallback was taken: 0x008B0610 / 0x00856B10 land with their two
   deletes; 0x0093E2D0 (RESULTS HELD), its delete and the 0x00661ED0 move wait for a shared-header port (`PRIORITY beh33`). nf305 0x00661ED0
   stays open, noted.

## Coordinator checks
Header bases unchanged since the agent's worktree (ab10da5cb4); hdrcheck2 187 `=same`, includer proof 2,100 / 2,100 SAME (agent).
land_check pre PASS x3; land 6 + 2 + 2, 0 held. pk: no leaf-referenced NEQ; uUA's NEQ debt line is NEQ in HEAD's object too; gained copies
are NOADDR pick-any notes (R524-1). Witness OK x3; derived NF501 add `?UpdateAction@CThingCreatureBase@@IAEXXZ` -> 0x006643C0 (witness
0x006644F0) slotscreened and applied. Tracker exactly the 5 expected moves (0x004C7AA0, 0x006643C0, 0x006A4D10, 0x00856B10, 0x008B0610;
agree_pdb 33,651, agree_std 5,485).

## Open (`PRIORITY beh33`)
0x0093E2D0 port (closes nf305); 0x0074BAA0 port; 0x00849700 / 0x00849380; full ports of the four uUA in-place rows (debt); the 0x013B86D5
lead (one Ego_d source); the behaviour pool (61 rows).
