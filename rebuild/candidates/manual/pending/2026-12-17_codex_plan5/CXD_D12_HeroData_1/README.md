# CXD_D12_HeroData_1

Base: 2b7d5c4d69d6b49373c2856480e080ddb9114359

17 proposals across 23 records. Six unresolved. Tracker inputs match 4618c31b, giving 17 standin and six split_unknown. All proposals demangle. Pending checks passed against 1,551 ledger lines, kit reservation passed and the 62 reference addresses have no P2_GSD_2 file overlap. No source edits, header claims, builds or measured moves.

## Navigation and morphs

The CTCPhysicsNavigator slots at 01266314 line up with the physical offsets of all three consecutive vectors. Coordinate 006b01d0 with the base class. For the 16-byte mesh part vector at 00728980, the 00728a40 and 00728b10 element copies use MeshIndex +0 and the texture morph buffer +4. The vector growth and resize are identified by 00728d10 and CXD_C10_VectorOperations_1 at 00728f80. LEFT describes the weaker 00728650 candidate separately.

## Combat and stealth

The 00730a00 map lead needs P2 door callers 00730c00 and 00730dd0 and contacts 0065f604, 0065fba4 and 0066b280. It was screened out of automation. Coordinate the spotlight Reset with 00732330 in CXD_C10_CountedPointerOperations_1. For binder-only 00736df0, P2 007374f0 owns the physical row. Raw code confirms the callback. The P3 combo helper at 00738f30 supplies CGetMaxComboStage.

The melee definition element follows 007366c0 and the 00736640 to P3 00739bc0 insertion chain, consistent with 00737190 in CXD_C10_VectorOperations_1. Shared 00736590 also calls 00738c20. Coordinate with P2 00737f80 before any shared definition pointer change. The size-body rule requires per-type equality proof and unchanged outside includers. No macro is proposed here. The stealth records depend on P3 00748690 and 01237f1c plus the 008af5f0 caller.

## Mode and spline ownership

The local 00741eb0 binder implies an Intangible destructor, but the wrapper already released its own action at +60 via 0048c5c0. Its next call 0073a5d0 handles the immediate parent. Retail RTTI 01268514 gives CModeIntangible, CModeDragonBase and CTCCreatureModeManager::CModeBase in that order. Constructor 00741db0 installs 012684e0 and 01268514. The layout and restored P2 table 012673cc confirm the parent teardown. No contact is proposed with the separate G pilot at 00743a40.

For the spline keys, 0075f470 supplies a mutable input range to 0075f130 despite the current const input placeholder. Coordinate the nested owner with P2 0075f1f0 and P3 0075f860 and 0075fae0, plus 0075f0e0 and 0075f3e0. Require fresh pending, reservation and tracker checks before applying any of these names.

## Additional address references

- 00726700  `?ResetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z`  
  pdb. Ego_r 0073d640 and FableWin 0252b550. Slot 31 at 01266314 calls base ResetPosition 006b01d0 then copies the vector into PositionToNavigateTo +0x89 and ForcedMoveToPos +0xa1.
- 00726780  `?ApplyControlledImpulse@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z`  
  pdb. Ego_r 0073d7b0 and FableWin 0252b620. Slot 81 of the 01266314 navigator table adds all three input coordinates to AdditionalImpulse at +0x95.
- 007323d0  `?Reset@?$CCountedPointer@VCSpotLightInfo@CTCSpotLight@@@@QAEXPAVCSpotLightInfo@CTCSpotLight@@@Z`  
  pdb. Ego_r 0074a5b0 and FableWin 025842e0. CTCSpotLight::OnCreate 00731e20 and OnSerialise 007320e0 reset the nested spot light data here. 00732330 is the corresponding DeleteData callback.
- 00733360  `?Update@CCombatAbility@@QAEXABVCCombatAbilityData@@@Z`  
  pdb. Ego_r 0074b4e0 and FableWin 024fb4c0. The routine decrements RepeatTimer and ActiveTimer. When ActiveTimer reaches -1 it scales SecondsToWaitBeforeRepeat from data +0xc to reload RepeatTimer.
- 00733410  `?GetCombatReducedDamage@CTCCombat@@QBEMMABVCThing@@@Z`  
  pdb. Ego_r 0074b590 and FableWin 02502350. Retail checks combat state via the creature at +0x24 and 006622a0, returning a float damage value. The second argument is a const CThing reference in both PDBs.
- 00733910  `?GetComboMaxStage@CTCCombat@@ABEJXZ`  
  pdb. Ego_r 0074cff0 and FableWin 024fe020. The private const query invokes 00738f30 for_each on animation entries with CGetMaxComboStage and checks the sentinel result.
- 00738810  `??$__find@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@V1@@std@@YIPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z`  
  std. 007366c0 RemoveMeleeFlourishAbility passes the typed CDefPointer<const CMeleeCombatAbilityDef> and range to this random-access four-way unrolled find. The earlier long element label loses the pointer type.
- 00747450  `?IsDangerThing@CTCStealth@@QBE_NABVCThing@@@Z`  
  pdb. Ego_r 00759a20 and FableWin 025929c0. 00748690 is a CFindDangerThing search over the +0x38 danger vector. The caller 008af5f0 checks membership through the stealth component.
- 00748a00  `??$_Construct@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@U12@@std@@YIXPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@ABU10@@Z`  
  std. CTCStealth danger entries match the typed 00748690 search. Placement copy installs 01237f1c for CIntelligentPointer<const CThing>, then copies NStealth::CDangerStatus and Timer words at +8/+12.
- 0075ef00  `??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z`  
  one-pdb:FableWin. FableWin 025d2ba0. Assigns a 56-byte key including its event string. Callers 0075f0e0, 0075f130 and 0075fae0 share the nested key type established by copy constructor 0075f1f0.
- 0075faa0  `?push_back@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEXABVCKeyCamera@CTCCameraPointScriptedSpline@@@Z`  
  std. The spare-capacity branch constructs a nested key via 0075f1f0 and advances by 56. The growth branch invokes 0075f860 _M_insert_overflow. Compare typed vector size 0075ee70.
