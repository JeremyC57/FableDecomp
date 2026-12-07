# Landing BEH34 (2026-12-07): uMN, uIS (stand-in selves), uES (CEventSoldItem ctor unit), uPW (CThingPlayerCreature::WorldUpdate)

| record | rows | kind |
|---|---|---|
| this (uMN) | 0x005D9050 stand-in self -> `?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ` (Ego_r + FableWin; the 0x005D9030 twin form; registered /Oa kept); new test; relabel | respell |
| `..._beh34_uIS` | 0x006621A0 `?M@S@@QAEDXZ` -> `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (Ego_r + FableWin; body `PDef->AbleToStrafe`); new test; relabel; T3 nf296 line "17-byte owner body: identity research" closed (`T3_CLOSED.tsv`) | respell |
| `..._beh34_uES` | 0x0084AF30 ported and respelt to `??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z` on the new `engine/NEntityEvents_CEventSoldItem.h`; 0x00849380 includes it instead of its row-local class (object identical to HEAD); derived `?GetType@CEventSoldItem@NEntityEvents@@...` -> 0x00811CF0 (that row's own landed spelling) | port x2 |
| `..._beh34_uPW` | 0x006AD9D0 CThingPlayerCreature::WorldUpdate full port (add-only CThingPlayerCreature.h `FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE`; pays the uUA in-place debt) | port |

## Rulings
1. **uES vtgate2 BAD, waived.** The ctor object's `??_GCEventBase@NEntityEvents@@UAEPAXI@Z` copy has `add esp,4` where retail's slot copy
   0x0057A502 (an /Os copy the linker kept) has `pop ecx`. vtgate2 leaves `??_G` copies to pk_all, which lists it NOADDR; symeq shows it
   identical (c25e82a3fbc6) to the copies landed 0x00669300 and 0x007C1000 already emit (evidence/symeq_CEventBase_G.txt), so the row adds no
   copy the build lacks. The /Os owner of 0x0057A502 is R-LINKORDER-1 debt, as before.
2. **uIS T3 nf296:** the identity-research line closed; the unit-4 line (binders 0x0093E5E0 / 0x0096EE90 declaring IsInCombatMode on a row-local
   CThing) was set aside for pre / land and restored unchanged; it stays open (`PRIORITY beh35`).
3. **uES macro reuse accepted.** `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION` is the established cross-header opt-in for that inline
   ctor / dtor form (CHitParameters.h, CTCWeaponTrail.h, CThingGameObject.h, NEntityEvents_CEventHitBase.h already use it).
4. **New header NEntityEvents_CEventSoldItem.h granted** (beh33 ruling 1: the second row now needs the class); it joins the BEH set.
   **HEADER_REQUESTS: engine/CCreatureActionBase.h granted to BEH35** (not in the DEF lane's set) for 0x006644F0.

## Coordinator fix in this landing
The four descriptive_names.tsv lines added at landing def27_lr were removed: their spellings are plain STLport instantiations, which the
tracker already counts as agree_std; the lines had moved them to agree_descriptive. The expected moves include those four
(agree_descriptive -> agree_std), so agree_std is back to the 5,489 the def27 record gives. One derived slot line, `??_ECEventBase` ->
0x0057A502, was applied and then removed (`??_E` slot lines are skipped; it moved 0x0057A502 agree_std -> split_fixable).

## Coordinator checks
Header bases unchanged since the agent's worktree; hdrcheck2 `=same` and 344 / 344 includers (uPW); the new header has no includers.
land_check pre PASS x4; land 1 + 1 + 2 + 1, 0 held. pk PASS x4 (no NEQ). Witness OK x4. Tracker exactly the 7 expected moves (0x005D9050,
0x006621A0, 0x0084AF30 to agree_pdb; the four def27 STLport rows back to agree_std); agree_pdb 33,657, agree_std 5,489.

## Open (`PRIORITY beh35`)
0x006644F0 (CCreatureActionBase.h); 0x0093E5E0 / 0x0096EE90; 0x00811040 dtor `UAE`; 0x00811E90 `??_G`; 0x0084AE80 CEventReceivedItem ctor; the
0x013B86D5 lead; the behaviour pool (61 rows: the smallest need their callee ctors ported first, e.g. 0x00742730 needs 0x0073FDB0).
