# CXD_D12_InventoryComponents_1

Base: 4618c31bf292db07ada05cb9b42234f0198e1d81

17 proposals across 24 records with seven unresolved. The refreshed tracker reports 21 standin and three split_unknown. The pending check passed against 1,201 ledger lines. All 17 spellings demangle with llvm-undname. Kit reservation passed. The wider 53-address scan identifies P2, P3 and shared dependencies. No source edits, builds, header claims or measured moves.

## Superseding the earlier 005f9eea LEFT

CXD_C11_VectorMaps_1 lacked an independent comparator for the two-word value pushed at 005947b6. CTCInventoryAbilities provides that evidence. The retail offsets are asserted in engine/CTCInventoryAbilities.h. Ego_r struct_layouts_egor.tsv gives the corresponding PDB offsets.

| Insert | Field | Retail | Ego_r | Owner method | LowerBound | push_back | Sort |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 005f9e36 | AbilityButtons | +16ch | +400 decimal | 005f6423 | 005f7f4c | 005f9c4f | 005fa47d |
| 005f9eea | ExpressionButtons | +1c8h | +520 decimal | 005f66d9 | 005f7fdf | 005947b6 | 005fa496 |

Both retail Insert bodies dereference two arguments, append the resulting pair and set Dirty at +0dh. The distinct append targets agree with those in SetAbilityToButton and SetExpressionToButton. The associated typed sort specializations distinguish CKeyPairCompareLess<long,EHeroAbility> from CKeyPairCompareLess<long,long>. FableWin supplies the exact Insert names at 01ed35d2 and 01ed4c74. The method in engine/CVectorMap.h appends and sets Dirty. These replace the earlier descriptive Add proposals. The existing 005f9eea record has only the placeholder self. Neither proposed Insert spelling already has another home. This supersedes only the earlier LEFT entry at 005f9eea.

## Other identities

FableWin records the three exact CThing::GetTC<T>(T**) symbols. ETCInterfaceType.h and the three component headers confirm the lookup constants against their StatGetInterfaceType methods. CThing.h supplies the bitset and component map layout.

005c2831 in CXD_C10_GameAndEngineCollections_1 binds the 005c1121 fill call. 005c1489 and 005f8310 in CXD_D12_GameAndEngineTypes_1 provide the adjacent backward and const input forms. The push_back decision follows the same pre-sentinel insertion as the proposal at 00593f00. The duplicate backward wrappers remain unresolved even though their targets identify the element types.

The CCategory range helpers at 005c2929 and 005c2954 follow the same-TU item instantiations at 005c0df0 and 005c0e1b. Their caller 005c2c65 uses local const input and unsigned long declarations. The proposed specializations use mutable relocation ranges and unsigned int size_type, consistent with the item templates and vector growth from mutable storage. Reconcile those choices with both caller owners before proof.

## Coordination

P2 controls 005947b6. P3 controls 005c0c24, 005c0e1b, 005c12fa, 005c2086, 005f7b76, 005f7b9b, 005f7c13, 005f7c3a, 005f7e23, 005f7e52, 005f7fdf, 005f847f, 005f88c8, 005f8c63, 005f9379 and 005f9c4f. The caller 005c2c65 and evidence row 005f66d9 are shared by B and C. No edits are proposed in other producers' rows here. Refresh caller closure, shared ownership, pending decisions, reservations and the tracker before applying.

## Additional address references

- 005c1140  `??$uninitialized_fill_n@PAVCItem@NInventory@@IV12@@std@@YIPAVCItem@NInventory@@PAV12@IABV12@@Z`  
  std. Passes a local tag by reference to typed 005c0e1b, std::__uninitialized_fill_n<CItem*,unsigned int,CItem>. The outer STLport fastcall wrapper receives the first two arguments in registers.
- 005c13f9  `??$__copy_ptrs@PAVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PAV12@00ABU__false_type@0@@Z`  
  std. 005c12fa assigns mutable CItem elements. This forwards the result pointer, empty random-access tag and null distance pointer. The const input specialization is at 005c1474.
- 005c171f  `??$GetTC@VCTCPhysicsBase@@@CThing@@QAE_NPAPAVCTCPhysicsBase@@@Z`  
  one-pdb:FableWin. FableWin 020d7c90. Component bit 2 and lookup key 2 are TCI_PHYSICS per ETCInterfaceType.h and CTCPhysicsBase::StatGetInterfaceType. CThing::GetTC(T**) uses the same +20h bitset and +44h map.
- 005cc364  `??$GetTC@VCTCCarryable@@@CThing@@QAE_NPAPAVCTCCarryable@@@Z`  
  one-pdb:FableWin. FableWin 0221be90. The presence test and map lookup select 47h, TCI_CARRYABLE in ETCInterfaceType.h, the value returned by CTCCarryable::StatGetInterfaceType.
- 005f823b  `??$__copy_ptrs@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z`  
  std. 005f7b76 copies mutable EHeroAbility elements. The forwarder supplies the random-access tag and zero distance pointer for the nontrivial STLport branch.
- 005f8250  `??$__copy_ptrs@PAU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PAU10@00ABU__false_type@0@@Z`  
  std. Mutable pair<long,EHeroAbility> specialization per 005f7b9b with the tag and null distance pointer. The const-source companion at 005f8310 calls 005f7c3a.
- 005f82fb  `??$__copy_backward_ptrs@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z`  
  std. Mutable EHeroAbility pointers. The random-access tag and zero distance pointer feed typed __copy_backward at 005f7c13.
- 005f8c0a  `??$__copy_ptrs@PAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@00ABU__false_type@0@@Z`  
  std. Tag and distance dispatch to 005f847f, which fixes both mutable pointer ranges to CDefPointer<const CHeroAbilityDef> elements.
- 005f8f50  `?push_back@?$list@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXABW4EHeroAbility@@@Z`  
  std. The stored sentinel itself is passed to EHeroAbility list insert 005f88c8. Inserting before end appends, matching the 00593f00 push_back wrapper.
- 005f911d  `??$__copy_ptrs@PBU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@0@PBU10@0PAU10@ABU__false_type@0@@Z`  
  std. Tag and distance dispatch to 005f8c63, whose const input and mutable output point to pairs of long and CDefPointer<const CHeroAbilityDef>.
- 005f99de  `??$GetTC@VCTCHeroExperience@@@CThing@@QAE_NPAPAVCTCHeroExperience@@@Z`  
  one-pdb:FableWin. FableWin 01900b00. Presence bit and map key 68h match ETCInterfaceType.h TCI_HERO_EXPERIENCE, also returned by CTCHeroExperience::StatGetInterfaceType.
- 005f9a29  `??$uninitialized_fill_n@PAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@IU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@0@PAU10@IABU10@@Z`  
  std. Local tag forwarded to typed 005f9379. The outer uninitialized_fill_n takes the same pair<long,CDefPointer<const CHeroAbilityDef>> range, unsigned count and value without the tag.
