# runs/uOC2 (agent BEH46, 2026-12-07): the fifth AddAction -> PushAction caller 0x00908C80, with the InterruptableNearAttack ??_G it emits -- READY

2 rows, ACCEPT 2/2 strict headers + strict leaf, first attempt. Grades on HEAD alone; its CCreatureAction_VillagerBackOff.h is byte-identical to uOC's (land after uOC,
or alone: the header is the same either way).

| address | change | grade |
|---|---|---|
| 0x00908C80 ?OnCreate@CCombatSequence_VillagerNearAttack@@UAEXXZ | port (self unchanged): row-local models -> CCombatSequence_VillagerNearAttack.h + CCombatSequenceBase.h (_ACCESSORS) + CCombatAction.h + the NEW CCreatureAction_InterruptableNearAttack.h (`_VIRTUAL_MODEL` + `_INLINE_CTOR`) + CCreatureAction_VillagerBackOff.h (`_CTOR`, as uOC) | RELOCATION_MATCH PASS |
| 0x006F7F90 ??_GCCreatureAction_InterruptableNearAttack@@UAEPAXI@Z | port + respell from the made-up free `?CCreatureAction_InterruptableNearAttack_scalar_deleting_destructor@@YIPAXPAV...@@HI@Z` (FableWin 0x023F2BA0, one PDB), the BEH45 uCT 0x006F7FD0 form | RELOCATION_MATCH PASS |

- **New header** engine/CCreatureAction_InterruptableNearAttack.h (hand-written: gen_class_headers.py emitted none; hdrcheck2 NEW): opt-in only, Clone 0x006F8610 /
  Initialise 0x0087C7C0 slot overrides (labels_rtti_port.tsv, PDB spelling) and the inline FableWin ctor `(CThingCreatureBase&, CThing&)` (one PDB; the landed COMDAT
  copy 0x00906BA0 already has that self). The emitted ??_7 reads 81/81 OK in vtgate2 (both objects). sizeof assert 0x114.
- **TABLE_CHANGES** (1 delete): `??0CCombatAction_0097d050@@...` (no PDB set), emitted only by 0x00908C80 (the only other caller 0x00908810 uses the PDB form).
- **HAND_TABLE_CHANGES** (1 rewitness): `?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z` 00908c80 -> 00909070 (0x00909070 / 0x009091D0 / 0x00909520 still emit it).
- **T3_PULL** (1): the nf287 entry-31 line (binder token `??0CCombatAction_0097d050@@...` [00908c80 defines CCombatAction_0097d050]): this port removes that token.
- pk_all NEQ=0; vtgate2 OK 2/2; land_check pre (no-claim) PASS; hdrcheck2 NEW + VillagerBackOff `=same`, includer proof 2/2 SAME. EXPECTED_MOVES 2
  (0x006F7F90 rtti_identified -> agree_pdb, 0x0097D050 split_fixable -> agree_pdb).
