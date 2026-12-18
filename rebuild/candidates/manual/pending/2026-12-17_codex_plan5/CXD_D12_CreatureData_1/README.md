# CXD_D12_CreatureData_1

Base: 50f2b33e8d3595c979d7f0a34c7d8b736617eaa7

14 proposals across 26 records, with 12 unresolved. The scope includes 00721890 to close the 0071f570 sorting path. Tracker inputs match 4618c31b. 21 standin and five split_unknown. All proposals demangle. The pending check passed against 1,494 ledger lines and kit reservations passed. The reference scan covered 59 addresses. No source edits, header claims, builds or measured moves.

## Gameplay and appearance

At 006e6570 the two namespaced stand-ins must be reconciled with P3 conversation routines and the CCharString copy. The CGameScriptInterface pair uses protected access in both PDBs. The combat lookup requires nested CDefendingCombatantInfo::CCombatWheel and a CCombatTypeDef reference in 006e9700. The NAnimationEvents::CManager lookup depends on P3 006faf80, whose LowerBound specialization supplies the unsigned key and 32-event vector. The one screened-out map lead at 0071a500 is slot 4 on the 012659fc RTTI table of NTCScriptedControl::CActionOverheadTalkToThing.

At 007088b0 the old second long is the bitwise copy of the float RenderSizeX in CModifierGraphic. Both adjacent P3 vector families are typed. The definition pointer release matches the decrement at +4 and slot 1 call documented in CDefPointer.h. This proposal does not request a size-body opt-in. P1 00706e00 owns the outer AppearanceModifiers vector call to 00709580.

## Hero morph sort

The 12-byte skeletal records carry a signed short priority at +4. P3 00721c10 and 00721400 plus 00720d30 in CXD_C10_InsertionAndHeapSort_1 bind this heap family. Coordinate 0071fe70, 0071ec60, shared 0071de80 and P3 007212d0. The 0071de80 binder currently uses a local texture label. Its 0071f570 call must use the same type as the 00721890 caller. The separate 24-byte shift at 0071edd0 follows the 00721fe0 and 007218e0 texture layer path through 00721360 and shared 00720cb0 in that prior kit. Raw calls from 0071f7bc, 0071ffdc and 0072069c also reference the backward loop. Inspect those wrappers before claiming closure.

The 0071f4e0 placement copy agrees with the tree and the mapped pair named at 0071f9f0 in CXD_D12_GameAndEngineRecords_1. The unbound twin at 0071eae0 needs separate evidence. Check P3 0099ec30 and shared caller files after dependencies land. Require a fresh tracker and pending and reservation checks before any port.

## Additional address references

- 006e73b0  `?FreezeControls@CGameScriptInterface@@IAEXXZ`  
  pdb. Ego_r 00710610 and FableWin 024672d0. Retail checks player life then passes CurrentPlayer +0x1c to 00449a30 FreezePlayerControls via PlayerManager +0x14.
- 006e73e0  `?UnfreezeControls@CGameScriptInterface@@IAEXXZ`  
  pdb. Ego_r 00710640 and FableWin 02467350. Same paired order after FreezeControls, with PlayerManager +0x14 and CurrentPlayer +0x1c and an explicit 00449a50 UnfreezePlayerControls call.
- 006e84a0  `?IsCombatRingOuterRing@CCombatWheel@CDefendingCombatantInfo@@QBE_NABVCCombatTypeDef@@J@Z`  
  pdb. Ego_r 00711570 and FableWin 024109c0. 006e9700 IsCreatureOnOuterRing invokes this bounds check on 28-byte rings. It compares Ring.Index +8 with the combat type field at +0x48.
- 006f9560  `?GetPExtraAnimEvents@CManager@NAnimationEvents@@ABEPBV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@K@Z`  
  pdb. Ego_r 0071eb50 and FableWin 023f74f0. The manager searches AnimToExtraEventsMap at retail +0x2c by unsigned long via 006faf80 and returns the matched CSmallVector<CEvent,32> value address or null.
- 0071ecf0  `??$__push_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z`  
  std. 0071f650 calls this upward heap adjustment on the same 12-byte skeletal entry and weight pairs. Compare the signed short Priority at +4. Ego_r 00569450 confirms the pair, integer distance and comparator.
- 0071f650  `??$__adjust_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z`  
  std. 00721c10 and 00721400 lead to this 12-byte weighted entry sift-down and its 0071ecf0 push. Ego_r 005698c0 identifies the same pair and comparator. Retail passes the pair by value and uses the STLport integer distance type.
