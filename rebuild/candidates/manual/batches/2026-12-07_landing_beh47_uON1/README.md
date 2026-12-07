# Landing BEH47 (2026-12-07): the 27 AddAction emitters (uON1-4), three `??_G` rows (uGD) and uLC2: T3 nf303 closed

Landing order uON1, uON2, uON3, uON4, uGD, uLC2 (32 rows).

| record | rows | kind |
|---|---|---|
| this (uON1) | 10 OnCreate rows whose action ctor is already in the PDB form; new `_CTOR` for the four Fodder ctors, VillagerAttack / Advance and LeapLong; ends 0x008BFBE0's split; 6 replace, 2 delete | port |
| `..._beh47_uON2` | 0x00906D20 / 0x00906DB0 / 0x0090A550 (retail inlines the action ctor): `_INLINE_CTOR` for BanditKingBackOff / Advance; new hand-written CCreatureAction_ForcePushInto.h | port |
| `..._beh47_uON3` | 0x00909070 / 0x009091D0 / 0x00909520, the last emitters of `?AddAction@CCombatSequenceBase@@` | port |
| `..._beh47_uON4` | the remaining OnCreate rows; `_CTOR` in seven action headers; new hand-written CCreatureAction_TrollIdle.h / CCreatureAction_MidAttack360.h; deletes the shared `?AddAction@` / `?OnCreate@CCombatSequenceBase_008b0650@@` lines; 1 hand rewitness | port |
| `..._beh47_uGD` | `??_G` rows 0x00906F20 / 0x00906F00 / 0x008AE260 from made-up free selves to the FableWin `??_G` names (one PDB) | port |
| `..._beh47_uLC2` | ctor 0x008B0AB0 and PushAction 0x008B0B10 (BEH45's sources, re-gated); T3 nf303 retired | port |

## Rulings
1. **The three new hand-written headers are accepted on landing beh46 ruling 2's form.** ForcePushInto's `(CThingCreatureBase&, bool)`
   ctor is not an inference: FableWin lists `??0CCreatureAction_ForcePushInto@@QAE@AAVCThingCreatureBase@@_N@Z` in
   `combat_sequence_whisper.obj`, the same object as the Whisper sequences.
2. **uON4's callers bind the PDB ctor spellings now.** Six pointer-form ctor rows go split_fixable until their own ports (the split state
   already accepted for BanditKingAttack / Balverine).
3. **uLC2 lands.** nf303's line is retired through its T3_PULL. BEH47 compiled all 66 landed callers of the AddAction / OnCreate targets,
   and none emits a stand-in AddAction any more. nf293's FAMILY UNIT line is re-keyed from 0x008B0AB0, which landed self-unchanged, to the
   open family member 0x008B8200, so the family stays tracked (the 60 sequence `??_G` rows and the eleven pointer-form ctors).
4. **uON3's pk finding is waived under NF532-4.** The gained `??$GetSubDef@VCThunderBattleDef@@` pick-any copy in 0x00909070's object is
   symeq to the copy the landed 0x008DD7E0 already emits (`..._uON3/evidence/symeq_getsubdef.tsv`). HEAD's row emitted a NEQ made-up
   copy at the same address. uON3's witness ran alone.

## Coordinator checks
Header bases unchanged since the agent's worktree (613c4359dd). Two runs carried the same new ForcePushInto.h, and the copies are
byte-identical (GOTCHAS). land_check pre PASS x6; land 10 + 3 + 3 + 11 + 3 + 2, 0 held. The uON4 rewitness was applied after the land, and
the hand-line gate confirms it. pk 0 NEQ apart from ruling 4. Witness OK on all six.

Derived slot lines: 10. slotscreen kept 3 Clone selves and skipped the `??_E` CONFLICTs; the 3 were applied
(`DERIVED_TABLE_CHANGES_applied.tsv`).

Tracker shows exactly the 21 expected moves before and after the derived lines (`ALL_EXPECTED_MOVES.tsv`):
- 15 to agree_pdb, including 0x008B0B10 and 0x008B0650.
- Six action ctors to split_fixable.

agree_pdb is now 33,819.

## Open (`PRIORITY beh48`)
- The eleven pointer-form action ctors and the 0x008BFD60 binder.
- The 60 CCombatSequence `??_G` rows (nf293's family).
- The six InterruptableNearAttack declarers.
- The `??_G` leads 0x0097D130 / 0x008C0020 / 0x008C0040.
- 0x008BB6F0.
- 0x00525CD0.
- 0x00693B30 / 0x00693C70.
- 0x008CCD70 + 0x008CCC10.
- 0x00C26240.
- 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public FinishAction callers.
- SetKiller + OnDie.
- The pool (57).
