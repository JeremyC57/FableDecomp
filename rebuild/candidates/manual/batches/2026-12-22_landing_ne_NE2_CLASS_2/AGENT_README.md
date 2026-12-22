# NE2_CLASS_2: four destructors landed as CTCInventoryItem::OnDie take their real classes, and the receptor tables get every slot name

25 rows edited, 19 tracker moves. Class-rename trial 2 of 3 (owner decision 2026-12-22, EXTRA_RULES.md last section). Research: NR6, 2026-12-21.

**Problem.** Four destructors of unrelated classes had landed as `CTCInventoryItem::OnDie`, on row-local models. Their callers, the deleting destructors, bound
them under names of their own (`dtor`, `Dtor`, `CAttackPatternDef_dtor`, `CTCActivationReceptorChest_Destruct`), so nothing linked.

**Names.** All twelve are in the Ego_r.pdb and FableWin.pdb name sets. The class of each destructor follows from the deleting destructor that calls it, which is
slot 0 of a vftable with RTTI. Both PDBs flag all eight destructors compiler-generated.

| address | was | name |
|---|---|---|
| 0x00457B72 | CTCInventoryItem::OnDie | `??1CSpecialAbilitiesFireballSpellDef@@UAE@XZ` |
| 0x00457E77 | CTCInventoryItem::OnDie | `??1CSpecialAbilitiesBurntEffectDef@@UAE@XZ` |
| 0x00458504 | CTCInventoryItem::OnDie | `??1CAttackPatternDef@@UAE@XZ` |
| 0x004DE60A | CTCInventoryItem::OnDie | `??1CTCActivationReceptorBase@@UAE@XZ` |
| 0x00457B56 | scalar_deleting_destructor | `??_GCSpecialAbilitiesFireballSpellDef@@UAEPAXI@Z` |
| 0x00457E5B | scalar_deleting_destructor | `??_GCSpecialAbilitiesBurntEffectDef@@UAEPAXI@Z` |
| 0x004584E8 | CAttackPatternDef_vector_dtor | `??_GCAttackPatternDef@@UAEPAXI@Z` |
| 0x004E080B | CTCActivationReceptorChest_ScalarDeletingDestructor | `??_GCTCActivationReceptorChest@@UAEPAXI@Z` |
| 0x004E0844 | CTCActivationReceptorCreatureGenerator_ScalarDeletingDestructor | `??_GCTCActivationReceptorCreatureGenerator@@UAEPAXI@Z` |
| 0x004E08AB | CTCActivationReceptorDoor_ScalarDeletingDestructor | `??_GCTCActivationReceptorDoor@@UAEPAXI@Z` |
| 0x004E08E4 | CTCActivationReceptorRelay_ScalarDeletingDestructor | `??_GCTCActivationReceptorRelay@@UAEPAXI@Z` |
| 0x007F7A50 | ScalarDeletingDestructor | `??_GCTCActivationReceptorBase@@UAEPAXI@Z` |

**Receptor slots (added 2026-12-22, after gate step 6 refused the first version for 0x004DE623).** With the shared headers the constructors emit the full vftables, so the landed rows in
their slots need their real names too. NE3 wrote the texts of 0x007F75B0, 0x004DE65D, 0x007F81C0, 0x007F81E0 and 0x004DE6B3 and the test of 0x007F81C0 for NE3_RECEPTOR_1; that kit is dissolved into this one.

| address | was | name | slot |
|---|---|---|---|
| 0x004DE643 | CTCActivationReceptorCreatureGenerator::GetInterfaceType | `?GetInterfaceType@CTCActivationReceptorBase@@UBE?AW4ETCInterfaceType@@XZ` | 21 of all five tables |
| 0x007F75B0 | Forward | `?Deactivate@CTCActivationReceptorCreatureGenerator@@UAEXXZ` | 29 of 0x012413EC |
| 0x004DE65D | T::Get | `?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorCreatureGenerator@@UAE_NXZ` | 30 of 0x012413EC |
| 0x007F81C0 | FableEndCut_007f81c0::EndCutFade | `?Activate@CTCActivationReceptorRelay@@UAEXXZ` | 28 of 0x012414EC |
| 0x007F81E0 | CTCInterface::EndCutFade | `?Deactivate@CTCActivationReceptorRelay@@UAEXXZ` | 29 of 0x012414EC |
| 0x004DE6B3 | T::Get | `?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorRelay@@UAE_NXZ` | 30 of 0x012414EC |

- 0x004DE643: the old name was a descriptive guess from one table. The address is slot 21 of the Base, Chest, Door, Relay and CreatureGenerator tables; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name
  GetInterfaceType for the base class and for no subclass. Its line in descriptive_names.tsv is deleted. No landed caller uses the old name.
- The other five: Ego_r.pdb and FableWin.pdb name each override, at the same slot of their class tables.
- 0x007F7700 CTCActivationReceptorBase::Deactivate moves without an edit: 0x007F75B0 was its last wrong caller.
- The six functions equal the landed ones apart from renamed symbols, and their objects emit nothing else.
- The shared text name `_Forward` is cleared by respell_batch (RESIDUAL_OK.tsv). NE3's own measurement agrees: 51 rows contain the word, none binds it (logs/resid_forward.log).

**Edit.** Each deleting destructor comes from the unit of its constructor (Option S, the landed form of 0x004E3259), and so do the destructors of the three def classes.
Seven constructors take the class from the shared header in place of a row-local copy: 0x00457E3A, 0x004584C7, 0x007F7710, 0x004DE660, 0x004DE68B, 0x004E07E3, 0x004DE623. Their
names and bytes do not change. 0x004DE60A uses the harness form of 0x004583FA.

**Headers.** engine/CTCActivationReceptorBase.h: opt-ins for the constructor, destructor, GetInterfaceType and OnKill, and for the chest and door classes. engine/CTCActivationReceptorRelay.h and
engine/CTCActivationReceptorCreatureGenerator.h: constructor, GetClassTypeName and, for the creature generator, OnSerialise, Validate and its two members. engine/CAttackPatternDef.h: the
constructor, behind an opt-in. engine/CTCBurntEffect.h: CSpecialAbilitiesBurntEffectDef, behind an opt-in, because the class has no header of its own (as CSpecialAbilitiesCreatureTintDef in
engine/CTCCreatureTintEffect.h). Some other rows keep a row-local copy of that class.

**Rows whose class gains its real virtual functions (EXTRA_RULES, ruling of 2026-12-22).** 17 rows: each row's own function equals the landed one apart from renamed symbols
and matches retail. Two rows (0x00457E3A, 0x004584C7) are equal as whole objects. pk_all --reach-vtables: every function in the column "added" is EQ at the address given; no NEQ, no NOADDR
copy that the row reaches. No vftable slot is wrong and every table has retail's length.

| row | added, EQ | unreached copies | removed (stand-ins) | vftable slots |
|---|---|---|---|---|
| 0x00457B56 | `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` (0x0041971E), `??0CSpecialAbilitiesFireballSpellDef@@QAE@XZ` (0x00457B35), `??1CSpecialAbilitiesFireballSpellDef@@UAE@XZ` (0x00457B72) | 13 | `?scalar_deleting_destructor@CSpecialAbilitiesFireballSpellDef@@QAEPAXI@Z` | 0x012345A4: 25 of 25, 25 by address |
| 0x00457B72 | `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` (0x0041971E), `??0CSpecialAbilitiesFireballSpellDef@@QAE@XZ` (0x00457B35), `??_GCSpecialAbilitiesFireballSpellDef@@UAEPAXI@Z` (0x00457B56) | 13 | `?CTCInventoryItem_OnDie@@YIXPAVCTCInventoryItem@@@Z` | 0x012345A4: 25 of 25, 25 by address |
| 0x00457E3A | none: whole object equal | 0 | none | |
| 0x00457E5B | `??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ` (0x00457E3A), `??1CSpecialAbilitiesBurntEffectDef@@UAE@XZ` (0x00457E77), `??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ` (0x00CD2D0B) | 13 | `?scalar_deleting_destructor@CSpecialAbilitiesBurntEffectDef@@QAEPAXI@Z` | 0x012346DC: 25 of 25, 25 by address |
| 0x00457E77 | `??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ` (0x00457E3A), `??_GCSpecialAbilitiesBurntEffectDef@@UAEPAXI@Z` (0x00457E5B), `??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ` (0x00CD2D0B) | 13 | `?CTCInventoryItem_OnDie@@YIXPAVCTCInventoryItem@@@Z` | 0x012346DC: 25 of 25, 25 by address |
| 0x004584C7 | none: whole object equal | 0 | none | |
| 0x004584E8 | `??0CAttackPatternDef@@QAE@XZ` (0x004584C7), `??1CAttackPatternDef@@UAE@XZ` (0x00458504), `??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ` (0x00CD2D0B) | 13 | `?CAttackPatternDef_vector_dtor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | 0x01234A1C: 25 of 25, 25 by address |
| 0x00458504 | `??0CAttackPatternDef@@QAE@XZ` (0x004584C7), `??_GCAttackPatternDef@@UAEPAXI@Z` (0x004584E8), `??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ` (0x00CD2D0B) | 13 | `?OnDie@CTCInventoryItem@@QAEXXZ` | 0x01234A1C: 25 of 25, 25 by address |
| 0x004DE60A | none | 9 and the harness `?DestroyCTCActivationReceptorBase@@YAXPAVCTCActivationReceptorBase@@@Z` | `?CTCInventoryItem_OnDie@@YIXPAVCTCInventoryItem@@@Z` |  |
| 0x004DE623 | none | 0 | none | 0x012413EC: 31 of 31, 27 by address |
| 0x004DE660 | `??_GCTCActivationReceptorDoor@@UAEPAXI@Z` (0x004E08AB) | 0 | none | 0x0124146C: 31 of 31, 25 by address |
| 0x004DE68B | `??_GCTCActivationReceptorRelay@@UAEPAXI@Z` (0x004E08E4) | 0 | none | 0x012414EC: 31 of 31, 28 by address |
| 0x004E07E3 | `??_GCTCActivationReceptorChest@@UAEPAXI@Z` (0x004E080B) | 0 | none | 0x01242084: 31 of 31, 25 by address |
| 0x004E080B | `??0CTCActivationReceptorChest@@QAE@AAVCThing@@@Z` (0x004E07E3) | 0 | `?CTCActivationReceptorChest_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | 0x01242084: 31 of 31, 25 by address |
| 0x004E0844 | `??0CTCActivationReceptorCreatureGenerator@@QAE@AAVCThing@@@Z` (0x004DE623) | 0 | `?CTCActivationReceptorCreatureGenerator_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | 0x012413EC: 31 of 31, 27 by address |
| 0x004E08AB | `??0CTCActivationReceptorDoor@@QAE@AAVCThing@@@Z` (0x004DE660) | 0 | `?CTCActivationReceptorDoor_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | 0x0124146C: 31 of 31, 25 by address |
| 0x004E08E4 | `??0CTCActivationReceptorRelay@@QAE@AAVCThing@@@Z` (0x004DE68B) | 0 | `?CTCActivationReceptorRelay_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | 0x012414EC: 31 of 31, 28 by address |
| 0x007F7710 | `??_GCTCActivationReceptorBase@@UAEPAXI@Z` (0x007F7A50) | 14 | `??0CThingPtrVector@@QAE@XZ` | 0x01271F7C: 31 of 31, 27 by address |
| 0x007F7A50 | `??0CTCActivationReceptorBase@@QAE@AAVCThing@@@Z` (0x007F7710) | 14 | `?ScalarDeletingDestructor@CTCActivationReceptorBase@@QAEPAXI@Z` | 0x01271F7C: 31 of 31, 27 by address |

The unreached copies are the inline STLport functions of the vector member, left over after inlining (reach=n in every row; not booked): `??$_Destroy@PAJ@std@@YAXPAJ0@Z`, `??$_Destroy@PAM@std@@YAXPAM0@Z`, `??$_Destroy@PAPAVCThing@@@std@@YAXPAPAVCThing@@0@Z`, `??$__destroy@PAJJ@std@@YAXPAJ00@Z`, `??$__destroy@PAMM@std@@YAXPAM00@Z`, `??$__destroy@PAPAVCThing@@PAV1@@std@@YAXPAPAVCThing@@00@Z`, `??$__destroy_aux@PAJ@std@@YAXPAJ0ABU__true_type@0@@Z`, `??$__destroy_aux@PAM@std@@YAXPAM0ABU__true_type@0@@Z`, `??$__destroy_aux@PAPAVCThing@@@std@@YAXPAPAVCThing@@0ABU__true_type@0@@Z`, `??0?$_STLP_alloc_proxy@PAJJV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@PAJ@Z`, `??0?$_STLP_alloc_proxy@PAMMV?$allocator@M@std@@@std@@QAE@ABV?$allocator@M@1@PAM@Z`, `??0?$_STLP_alloc_proxy@PAPAVCThing@@PAV1@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@PAPAVCThing@@@Z`, `??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z`, `??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@ABV?$allocator@M@1@@Z`, `??0?$_Vector_base@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@@Z`, `??0?$allocator@J@std@@QAE@ABV01@@Z`, `??0?$allocator@J@std@@QAE@XZ`, `??0?$allocator@M@std@@QAE@ABV01@@Z`, `??0?$allocator@M@std@@QAE@XZ`, `??0?$allocator@PAVCThing@@@std@@QAE@ABV01@@Z`, `??0?$allocator@PAVCThing@@@std@@QAE@XZ`, `??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z`, `??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV?$allocator@M@1@@Z`, `??0?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@@Z`, `??0__true_type@std@@QAE@XZ`, `??1?$_STLP_alloc_proxy@PAJJV?$allocator@J@std@@@std@@QAE@XZ`, `??1?$_STLP_alloc_proxy@PAMMV?$allocator@M@std@@@std@@QAE@XZ`, `??1?$_STLP_alloc_proxy@PAPAVCThing@@PAV1@V?$allocator@PAVCThing@@@std@@@std@@QAE@XZ`, `??1?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@XZ`, `??1?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@XZ`, `??1?$_Vector_base@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@XZ`, `??1?$allocator@J@std@@QAE@XZ`, `??1?$allocator@M@std@@QAE@XZ`, `??1?$allocator@PAVCThing@@@std@@QAE@XZ`, `??1?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@XZ`, `?deallocate@?$allocator@J@std@@QAEXPAJI@Z`, `?deallocate@?$allocator@M@std@@QAEXPAMI@Z`, `?deallocate@?$allocator@PAVCThing@@@std@@QAEXPAPAVCThing@@I@Z`.

**Slots without a table address.** Five tables have 3 to 6 slots whose PDB name is bound at no address yet. They are matched by slot position with the names of Ego_r.pdb and FableWin.pdb:

- CTCActivationReceptorBase 0x01271F7C: 8 `?HasFrameUpdate@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE647; 14 `?OnKill@CTCActivationReceptorBase@@UAEXXZ` 0x007F7850; 23 `?IsComponentSerialisable@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE64A; 30 `?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorBase@@UAE_NXZ` 0x004DE678
- CTCActivationReceptorChest 0x01242084: 8 `?HasFrameUpdate@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE647; 14 `?OnKill@CTCActivationReceptorBase@@UAEXXZ` 0x007F7850; 23 `?IsComponentSerialisable@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE64A; 28 `?Activate@CTCActivationReceptorChest@@UAEXXZ` 0x007FFC70; 29 `?Deactivate@CTCActivationReceptorChest@@UAEXXZ` 0x007FFCD0; 30 `?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorBase@@UAE_NXZ` 0x004DE678
- CTCActivationReceptorCreatureGenerator 0x012413EC: 8 `?HasFrameUpdate@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE647; 14 `?OnKill@CTCActivationReceptorBase@@UAEXXZ` 0x007F7850; 23 `?IsComponentSerialisable@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE64A; 28 `?Activate@CTCActivationReceptorCreatureGenerator@@UAEXXZ` 0x007F7650
- CTCActivationReceptorDoor 0x0124146C: 8 `?HasFrameUpdate@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE647; 14 `?OnKill@CTCActivationReceptorBase@@UAEXXZ` 0x007F7850; 23 `?IsComponentSerialisable@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE64A; 28 `?Activate@CTCActivationReceptorDoor@@UAEXXZ` 0x007F8120; 29 `?Deactivate@CTCActivationReceptorDoor@@UAEXXZ` 0x007F8140; 30 `?SetSelfTriggeringIfTriggerPresent@CTCActivationReceptorBase@@UAE_NXZ` 0x004DE678
- CTCActivationReceptorRelay 0x012414EC: 8 `?HasFrameUpdate@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE647; 14 `?OnKill@CTCActivationReceptorBase@@UAEXXZ` 0x007F7850; 23 `?IsComponentSerialisable@CTCActivationReceptorBase@@UBE_NXZ` 0x004DE64A

**Model error found by the slot check.** The first model lacked the base class's OnSerialise, HasFrameUpdate, OnKill, IsComponentSerialisable and slot 30 SetSelfTriggeringIfTriggerPresent, the
creature generator's OnSerialise, Validate and slot 30, and the relay's slot 30. The function bytes did not show it. The headers now have all 31 slots.

**Tests.** The tests of 0x004584E8, 0x00457B72, 0x00457E77, 0x00458504 and 0x004DE60A now compile the row's own source in; before, they tested a copy of the code. Every check is kept.
The new test of 0x007F81C0 makes the old test's checks (base Activate once, SetTriggerState once, with true) and adds the call order. The test of 0x004DE643 now compiles the row's own source in, same check.

**Gate steps 4 and 6, run before the hand-over.** Regrade with strict headers and strict leaf: 33 of 33 (logs/regrade_strict.log). vtgate2 on the 18 objects that define a vftable: 16 OK, among them all
five receptor tables; 0x00457E3A and 0x004584C7 keep their HEAD verdict (logs/vtgate2.log). No VT_ACCEPT line.

## Landing
- Queue subject: `land: four destructors landed as CTCInventoryItem::OnDie take their real classes, and the activation receptor vftables get every slot name, 25 rows, 19 tracker moves (NE kit NE2_CLASS_2)`
- Body: `Both PDBs name all eighteen; seven constructors move to shared headers so that their units emit the deleting destructors. 0x004DE643 is CTCActivationReceptorBase::GetInterfaceType, slot 21 of all five receptor tables, not the creature generator's.`
