# runs/uTP (agent BEH49, 2026-12-07): TrollProjectileAttack ctor 0x009080B0 with its caller 0x009079C0 and the vftable's made-up slot selves -- READY (independent)

5 rows, ACCEPT 5/5 strict headers + strict leaf (RELOCATION_MATCH + test PASS), all at the first compile. 0x00908140 has a new standalone test (tests/; the uAC2 form, registered pass line GETEFFECT_00908140_OK kept): the HEAD test linked the made-up extern "C" self (LINK_FAIL on the first grade).

| address | was | now | name source |
|---|---|---|---|
| 0x009080B0 | ??0CCreatureAction_TrollProjectileAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z (pointer form) | ??0CCreatureAction_TrollProjectileAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z | FableWin 0x02B41A50 (one PDB) |
| 0x009079C0 | ?OnCreate@CCombatSequence_TrollProjectileAttack@@UAEXXZ (row-local models; self unchanged) | same, on the shared headers (uAC3 form) | Ego_r + FableWin |
| 0x009085B0 | ?Clone@CCreatureAction_TrollProjectileAttack@@QAEPAVCCombatActionBase@@XZ (non-virtual, wrong return) | ?Clone@CCreatureAction_TrollProjectileAttack@@UBEPAVCCreatureActionBase@@XZ | Ego_r 0x0092EAE0 + FableWin 0x02B41AE0 |
| 0x00908140 | _CCreatureAction_TrollProjectileAttack_GetEffectName@4 | ?GetEffectName@CCreatureAction_TrollProjectileAttack@@MBE_NAAVCCharString@@@Z | Ego_r 0x0092EA90 + FableWin 0x02B41BA0 |
| 0x009084A0 | ?CCreatureAction_TrollProjectileAttack_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z | ??_GCCreatureAction_TrollProjectileAttack@@UAEPAXI@Z | FableWin 0x02B41BD0 (one PDB) |

- Header engine/CCreatureAction_TrollProjectileAttack.h (add-only, VM class): `_CTOR` (declaration) and `_ANIMNAME`, which gives the PDB member type
  `CCharString AnimName` at +0x118 and turns the three alignment bytes into unnamed bit-fields. With the flat `_pad_0x115[3]` member the implicit copy
  constructor copies the pad, grows, and VC7.1 stops expanding it in Clone (DIFF: `call ??0..@@QAE@ABV0@@Z`); with unnamed bit-fields it copies
  OverriddenAnim then AnimName, as retail 0x009085B0 does (EQ). Four moved FABLE_STATIC_ASSERT lines are re-pinned at their old lines (`_AT`), the only
  removed lines. hdrcheck2 default and every macro `=same`; includer proof 4/4 SAME.
- The ctor uses the uAC2 form through the landed TrollWhackGroundBase `_INLINE_CTOR` (CCombatActionBase target ctor 0x00857F30, priority 150).
  The ??_G row is the R48-3 form (implicit copy ctor; the implicit destructor destroys AnimName, `call 0x0099EAE0`, then ~CCombatActionBase).
- vtgate2: HEAD bindings BAD on the ported slots 11 / 82 only (logs/vtgate2.txt); OK 5/5 with VTG_EXTRA (logs/vtgate2_extra.txt).
- TABLE_CHANGES: 1 replace (the pointer-form ctor binder witnessed by 0x009079C0 -> the FableWin spelling) and 1 delete (`?ctor@FableEffectResult_00908140@@`,
  a made-up member emitted only by 0x00908140). wsweep after both: nothing missing. pk_all NEQ=0 x5 (0x009079C0's ReleaseData pick-any copy EQ).
- Callers: 0x009080B0 is called twice, both from 0x009079C0 (this run); the others are vftable slots. land_check pre (no-claim) PASS (no T3 line).
- EXPECTED_MOVES: 0x009080B0 agree_unverified -> agree_pdb; 0x00908140 / 0x009084A0 / 0x009085B0 rtti_identified -> agree_pdb; 0x0099EFE0 split_fixable
  -> agree_pdb (freed of the made-up binder).
