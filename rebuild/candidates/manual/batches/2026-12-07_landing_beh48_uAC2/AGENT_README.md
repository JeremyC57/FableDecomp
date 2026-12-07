# runs/uAC2 (agent BEH48, 2026-12-07): the TrollTunnel ctor with the TrollWhackGroundBase slot rows its vtable needs -- READY (independent)

4 rows, ACCEPT 4/4 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x00908160 | ??0CCreatureAction_TrollTunnel@@QAE@PAVCThingCreatureBase@@@Z (pointer form) | ??0CCreatureAction_TrollTunnel@@QAE@AAVCThingCreatureBase@@@Z | FableWin (one PDB) 0x02B41E00 | RELOCATION_MATCH PASS (HEAD test) |
| 0x008C5FD0 | ?Initialise@Fable_TrollInit_008c5fd0@@QAEXXZ (made-up struct) | ?Initialise@CCreatureAction_TrollWhackGroundBase@@UAEXXZ | Ego_r 0x008FD720 + FableWin 0x02A27ED0 | RELOCATION_MATCH PASS (new standalone test, registered pass line) |
| 0x00908090 | _CCreatureAction_TrollAngryGroundPound_GetEffectName@4 (made-up extern "C") | ?GetEffectName@CCreatureAction_TrollAngryGroundPound@@MBE_NAAVCCharString@@@Z | FableWin (one PDB) 0x02B41760 | RELOCATION_MATCH PASS (new standalone test) |
| 0x009081D0 | _CCreatureAction_TrollTunnel_GetEffectName@4 (made-up extern "C") | ?GetEffectName@CCreatureAction_TrollTunnel@@MBE_NAAVCCharString@@@Z | FableWin (one PDB) 0x02B41F90 | RELOCATION_MATCH PASS (new standalone test) |

- TrollTunnel derives from CCreatureAction_TrollWhackGroundBase (rtti_bases.tsv), so the ctor goes through the base. Retail inlines the base ctor
  (FableWin ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@@Z / ...@@0@Z, one PDB; no out-of-line copy in Fable.exe). The three
  derived ctors (0x00908000 / 0x009080B0 / 0x00908160) all pass priority 150 and a zeroed CSoundPair, so the base ctor carries both. New add-only
  opt-in FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_INLINE_CTOR (two inline ctors in the `_CLASS` class). VC7.1 drops the dead base vptr
  store, as retail does. The static asserts that moved are pinned (`FABLE_STATIC_ASSERT_AT` 28 / 48 / 49).
- The ctor emits the TrollTunnel and TrollWhackGroundBase vtables. Their slot 12 (0x008C5FD0) and slot 82 (0x009081D0) were made-up selves, so
  they are ported here too. vtgate2: the HEAD-bound log (logs/vtgate2.txt) shows only those two slots BAD (they want the made-up HEAD spellings).
  With the run's SELF_SYMBOLS as VTG_EXTRA (logs/vtgate2_extra.txt), GATE2 is OK 4/4 (the BEH41 / BEH42 precedent).
- 0x00908090 is TrollAngryGroundPound's slot 82, with the same body. It is ported here although its ctor 0x00908000 is held (HELD.tsv: slot 3
  PerformAction 0x008C63A0 needs a creature member at +0x1C8 that no header models).
- TABLE_CHANGES (2 delete): the made-up `?ctor@FableEffectResult_<addr>@@QAEPAXPBD@Z` binders of 0x0099EFE0, each emitted only by its own row (source
  grep). The ports call ??4CCharString@@QAEABV0@PBD@Z (bound, witness 00404970). wsweep after the lines: nothing missing.
- Headers: CCreatureAction_TrollWhackGroundBase.h (new `_INLINE_CTOR`), CCreatureAction_TrollTunnel.h (comment only). hdrcheck2 2 CHANGED, every macro
  `=same`; includer proof 22/22 SAME.
- pk_all NEQ=0; land_check pre (no-claim) PASS. EXPECTED_MOVES: 0x00908160 split_fixable -> agree_pdb; 0x008C5FD0 / 0x00908090 / 0x009081D0
  rtti_identified -> agree_pdb.
