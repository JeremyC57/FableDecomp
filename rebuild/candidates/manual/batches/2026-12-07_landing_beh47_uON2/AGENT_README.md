# runs/uON2 (agent BEH47, 2026-12-07): three nf303 OnCreate rows whose action ctor retail inlines -- READY (lands AFTER uON1)

3 rows, ACCEPT 3/3 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS); re-graded after a comment-only Identity edit. Self unchanged on every row.
Grades on HEAD alone; **lands after uON1** (its two deletes retire stand-in lines whose other emitter is a uON1 row).

| address | self | action (inline ctor) | grade |
|---|---|---|---|
| 0x00906D20 | ?OnCreate@CCombatSequence_BanditKingBackOff@@UAEXXZ | BanditKingBackOff: out-of-line StrafeBackward ctor 0x008BFD60, then vtable 0x0128DA6C (new `_INLINE_CTOR`) | RELOCATION_MATCH PASS |
| 0x00906DB0 | ?OnCreate@CCombatSequence_BanditKingAdvance@@UAEXXZ | BanditKingAdvance: out-of-line StrafeForward ctor 0x008BFD00, then vtable 0x0128D924 (new `_INLINE_CTOR`) | RELOCATION_MATCH PASS |
| 0x0090A550 | ?OnCreate@CCombatSequence_WillForcePush@@UAEXXZ | ForcePushInto: CCombatActionBase ctor 0x00858030 (150, zeroed CSoundPair), vtable 0x012783D4, OnlyHitEnemies = true (NEW header) | RELOCATION_MATCH PASS |

- **Headers** (`HEADERS/engine/`): CCreatureAction_BanditKingBackOff.h / _BanditKingAdvance.h (add-only `_INLINE_CTOR`: FableWin.pdb only, one PDB,
  `??0CCreatureAction_BanditKing{BackOff,Advance}@@QAE@AAVCThingCreatureBase@@0@Z` 0x02B3FC50 / 0x02B3FED0; the plain assert after it pinned) and the
  **NEW hand-written CCreatureAction_ForcePushInto.h** (landing beh46 ruling 2 form: gen_class_headers.py emitted nothing for the class although Ego_r has a
  layout). Its model: base CCombatActionBase (rtti_bases), slots 11 Clone 0x008AE2F0 / 12 Initialise 0x008B9FF0 (labels_rtti_port, Ego_r + FableWin
  spellings), the one Ego_r member `bool OnlyHitEnemies` (Ego_r +0x12c = right after the Ego_r CCombatActionBase, so retail +0x114), sizeof 0x118 pinned from
  retail's `push 0x118` (0x0090A558), and the `_INLINE_CTOR` `??0CCreatureAction_ForcePushInto@@QAE@AAVCThingCreatureBase@@_N@Z` (FableWin 0x02B46010,
  one PDB; the (creature, bool) ctor sits in the combat-sequence module's address range next to the Fodder ctors, the (creature) ctor 0x02AAAF10 next to
  SetOnlyHitEnemies in the spell module). RULINGS_NEEDED 1 asks for the same acceptance as ruling 2. hdrcheck2: 2 CHANGED `=same`, 1 NEW; includer proof 6/6 SAME.
- **TABLE_CHANGES** (2 delete): `??0CCombatAction_008bfd60@@...` (witness 0x00906D20) and `??0CCombatAction_008bfd00@@...` (witness 0x00906DB0). Source grep:
  each token's only other emitter is a uON1 row (0x009076C0 / 0x00908FE0), so uON1 must land first. The PDB lines are bound (witnesses 0x00908F20 / 0x009061E0).
- vtgate2 GATE2 OK 3/3 on the three emitted vtables (81 slots each; slot 0 `??_E` vs the landed `??_G` 0x00906F20 / 0x00906F00 / 0x008AE260 bytes EQ;
  those three `??_G` rows carry made-up free selves: NAME_FIXES leads, the BEH46 slotscreen `??_E` CONFLICT case, no derived slot line proposed).
- pk_all NEQ=0 on all 3; relocation symbols: new/delete and the three `??_7` (defined here); land_check pre (no-claim) PASS.
- EXPECTED_MOVES (cumulative trksim, the step after uON1): 0x008BFD00 split_fixable -> agree_pdb. 0x008BFD60 stays split: 0x00909FD0 (an InterruptableNearAttack local declarer,
  scope 3) binds `??0CCombatAction_GenericResponseToDrain@@...` there.
- The shared 0x008B0650-family stand-in lines keep witness 0x009062A0 (run uON4). No T3 line retired.
