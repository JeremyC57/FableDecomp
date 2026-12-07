# Landing BEH52 (2026-12-07): the two `_Retail` stand-in selves (uRS) and NymphGetHitDie FrameUpdate (uNG); uLU held again

uRS and uNG land (4 rows). BEH52's re-gated uLU stays held (R52-1); its README, table and link log are in `held_uLU/`.

| record | rows | kind |
|---|---|---|
| `..._beh52_uRS` | 0x00907670 TrollOpeningGroundPound OnStart and 0x00908DA0 BattleCharge IsValid: selves re-keyed from the stand-in `_Retail` spellings to the PDB selves (their Leaf since HP7); the row-local models now come from engine/CWorld.h and engine/CMainGameComponent.h | port |
| this (uNG) | 0x008C9F40 NymphGetHitDie::FrameUpdate, self QAE to UAE (Ego_r + FableWin), on a new add-only `_FRAMEUPDATE` in engine/CCreatureAction_NymphGetHitDie.h; one define added to the landed Option S owner 0x006F5C10 (R52-2); 1 delete (`?GetProgress@CCombatActionBase@@QAEMXZ`, whose only emitter was 0x008C9F40) | port |

## Rulings
1. **R52-1, uLU held again.** BEH52 answered R51-A: the vcall thunk 0x005271B0 needs no owner source. A TU that only takes
   `&CThing::OnLevelUnload` in an unnamed-namespace helper emits retail's 8 bytes (MATCH), so no object becomes newly NEQ.

   uLU still keeps a stand-in for SaveThingsOnLevelReadyForUnloading in 0x00525CD0 / 0x00525D90 (R42-2 case, DEBT.tsv). pk reads that
   stand-in as strong (NODUPLICATES), and uLU respells 0x005252B0's own landed self to the same PDB spelling. A real VC7.1 link of
   0x005252B0's new object with either object then fails LNK2005; HEAD's objects link clean, and an `inline` stand-in fails too
   (`held_uLU/linkt.txt`). A newly failing link is a new failure, so uLU waits for the thing_manager.obj chain: 0x005239C0
   RuntimeSaveEntities, then 0x005252B0 on the shared headers, so 0x00525CD0 needs no stand-in (`PRIORITY beh53`, BRIEF_BEH53 scope 1).
   GOTCHAS has both findings.
2. **R52-2, accepted (landing beh50 uDS precedent):** uNG adds one define to the landed owner 0x006F5C10. Its vtgate2 BAD lines go from 1012
   to 1011 (slot 56 fixed, none new); pk is identical to HEAD; all 30 includers regrade MATCH / RELOCATION_MATCH + PASS, strict headers +
   strict leaf.

## Coordinator checks
NymphGetHitDie.h is unchanged since the agent's worktree; the change is add-only (6 lines). land_check pre PASS x2; land 2 + 2, 0 held. pk OK on
both; uNG's one debt line is 0x006F5C10's HEAD NEQ (R48-4). Witness OK: 42 of 42 control lines reproduced for uNG.

Derived slot lines:
- uNG derived 135; 133 are CONFLICT lines from 0x006F5C10's prototype model, skipped.
- Kept and applied (`DERIVED_TABLE_CHANGES_applied.tsv`): uNG's FrameUpdate line, plus the two slot lines skipped at landing beh51
  (0x00907670 / 0x00908DA0). Those now screen ok after uRS's re-key.

Tracker: exactly the one expected move (0x008C9F40 to agree_pdb). uRS's selves were already counted; the tracker reads their rows from the
Leaf. agree_pdb is now 34,023.

## Open (`PRIORITY beh53`)
- The thing_manager.obj chain, then uLU.
- BEH50's eight vftable leads.
- The 0x00859A20 FinishAction callers.
- The older queue lines.
- The scope-4 leads.
- The pool (57).
