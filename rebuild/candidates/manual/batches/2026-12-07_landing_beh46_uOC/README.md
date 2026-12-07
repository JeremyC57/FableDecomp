# Landing BEH46 (2026-12-07): uOC / uOC2 (the AddAction -> PushAction callers), uVK (VillagerAttackKnockdown), uDG (`?Dtor@` binders and 2StrikeCombo)

Landing order uOC, uOC2, uVK, uDG. uLC2 stays held (ruling 1).

| record | rows | kind |
|---|---|---|
| this (uOC) | callers 0x00906150 / 0x00906380 / 0x009092C0 (self QAEXXZ -> UAEXXZ) / 0x009093F0 onto the shared headers; the out-of-line action ctors 0x008BFB80 / 0x008BFBE0 from the pointer form to the PDB reference form; 2 replace, 7 delete; 5 hand rewitness lines (stand-in spellings still emitted by other rows, new witnesses 0x009062A0 / 0x009061E0 / 0x00909070, each checked against its compiled object) | port / respell |
| `..._beh46_uOC2` | the fifth caller 0x00908C80 on the new hand-written engine/CCreatureAction_InterruptableNearAttack.h; its `??_G` 0x006F7F90; T3 nf287 (entry 31) retired | port |
| `..._beh46_uVK` | VillagerAttackKnockdown ctor 0x0097CF90, Clone 0x0097D1C0 and IsBlockable 0x0097D0E0 on a `_NATURAL_TAIL` opt-in (pack 4, `_pad_0x115` dropped, sizeof / offsets unchanged; landing beh45 ruling 2); T3 nf319 / nf322 / nF325 retired | port |
| `..._beh46_uDG` | the two `?Dtor@` binder rows to `??_G` members 0x008B5480 / 0x008B4F50 (Ego_d carved, one PDB); 2StrikeCombo GetName 0x008B4F10 with a new test | port |

## Rulings
1. **uLC2 stays held. This corrects landing beh45 ruling 1.** nf303 cannot close with the five callers, because the binding table keeps
   one witness per symbol and undercounts. 24 landed OnCreate rows still emit `?AddAction@CCombatSequenceBase_008b0650@@`, and 3
   (0x00909070 / 0x009091D0 / 0x00909520) emit `?AddAction@CCombatSequenceBase@@`. BEH47 ports those 27, then lands uLC2 with nf303's line.
2. **The hand-written engine/CCreatureAction_InterruptableNearAttack.h is accepted.** The class is in FableWin only (no Ego_r layout), so
   the generator emitted nothing. The header adds no members over CCombatActionBase, and sizeof 0x114 is pinned from retail's
   `operator new`. The six landed rows that declare the class locally (0x00906BA0 / 0x006F8610 / 0x0087C7C0 / 0x009067B0 / 0x00909FD0 /
   0x006F5C10) are queued to move onto it.

## Coordinator checks
Header bases unchanged since the agent's worktree (020d97f016). land_check pre PASS x4; land 6 + 2 + 3 + 3, 0 held. The four T3 lines were
retired (`T3_PULL.tsv` in uOC2 / uVK). The 5 hand rewitness lines were applied after the land, and the hand-line gate confirms them in the
table. pk 0 NEQ on all 14. Witness OK on all four.

Derived slot lines: 33. slotscreen kept 27 and skipped the five `??_E` CONFLICTs on made-up `??_G` selves (0x006F7FD0 / 0x008C0020 /
0x008C0040 / 0x006F7F90 / 0x0097D130; queued). The 27 were applied (`DERIVED_TABLE_CHANGES_applied.tsv`).

Tracker shows exactly the 13 expected moves before and after the derived lines:
- 0x008BFBE0 to split_fixable (ends with 0x00908E00).
- The other 12 to agree_pdb.

agree_pdb is now 33,793.

## Open (`PRIORITY beh47`)
- The 27 AddAction OnCreate rows, then uLC2 (nf303).
- The 60 CCombatSequence `??_G` rows.
- The six InterruptableNearAttack local declarers.
- The `??_G` leads 0x0097D130 / 0x008C0020 / 0x008C0040.
- 0x008BB6F0.
- 0x00908E00.
- 0x00525CD0.
- 0x00693B30 / 0x00693C70.
- 0x008CCD70 + 0x008CCC10.
- 0x00C26240.
- 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public FinishAction callers.
- SetKiller + OnDie.
- The pool (57).
