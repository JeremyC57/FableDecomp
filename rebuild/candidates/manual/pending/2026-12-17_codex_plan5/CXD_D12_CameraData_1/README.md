# CXD_D12_CameraData_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

13 proposals across 21 records, eight unresolved. Tracker inputs match 4618c31b, giving 18 standin and three split_unknown. All proposals demangle and passed the pending check against 1,449 ledger lines. Kit reservation passed. The reference scan covered 61 addresses. No source edits, header claims, builds or measured moves.

## Screen effects and physics

The earlier 006a30d0 label suggests a pair with CThingObject. Raw retail RTTI proves two distinct smart pointer tables. 01238c6c names CThing and 0125a858 names CThingObject. The routine installs the former and writes the flag at +8, matching the packed CThingGraphicArgPasser in Ego_r and its typed 006a2f00 constructor. P3 006a3130 and 006a3180 perform the same operation for this nine-byte record. Check P3 and the 006a3c70 vector caller family when replacing the earlier model.

Table 0125d2c4 identifies CTCPhysicsBase. Its slot 39 mass test is IsGravityEnabled, bracketed by the gravity setter and navigator setter. Slot 45 resets the graphic flags on removal from the update list, paired with slot 46 OnAddedToUpdateList. Slot 71 is the by-value GetRHSet overload with a float parameter. The two PDBs and CTCPhysicsBase.h give all three signatures. The old long return models at 006b14b0 and 006b0190 need bool ABI proof. Preserve the class owner's virtual layout. The 006a4dc0 map lead binds P1 006b0210. Both 007038d0 and 00846410 need the same typed owner conversion.

## Nested containers and trophy actions

The priority stack contains one Ents array. Each 12-byte retail stack therefore invokes a vector copy at P1 006b6840. The outer vector growth at P3 006b7130 and the 006b6e10 typed loop establish the stack type. Entry construction at 006b6670 instead copies the nested theme weights via P2 006b58f0. Coordinate the related P3 entry copy at 006b62b0.

For the music map, Ego_r gives two CWideStrings, Gain, Offset and CacheToHD. The 20-byte value follows the long key. FableWin names the insertion method Insert and P1 006bf410 identifies the appended pair. The sort uses P3 006bf570 and 006bf480. Caller closure requires 006be080 and parked 006bf700 and 006bf720.

The landed 006dd690 source documents both trophy destructor placements and the verified base-first compiler order. The derived action has no extra state. Its 006df8c0 deleting destructor uses the same unusual field offsets as 006df7c0, matching the two implicit destructors. Preserve 006dd690 and coordinate P3 00a01c10 and 00693ef0. At 006dd740 the map lead requires conversion of 00845850. Both map leads were screened out of automation. Refresh the tracker and reservations after dependent kits land.

## Additional address references

- 006b0150  `?OnDroppedFromUpdateList@CTCPhysicsBase@@UAEXXZ`  
  pdb. Ego_r 006ecf60 and FableWin 02470750. Slot 45 at 0125d2c4 is between ReturnToDefaultInteractionFlags and OnAddedToUpdateList. It resets appearance persistence through 004bffd0 when removed from updates.
- 006b1450  `?GetRHSet@CTCPhysicsBase@@UBE?AVCRightHandedSet@@M@Z`  
  pdb. Ego_r 006ee040 and FableWin 0246dbd0. Slot 71 at 0125d2c4 writes the 24-byte 0137f9b4 value into the hidden destination and returns with ret 8. Slot 72 at 006b1290 returns the static set by reference.
- 006b6e40  `??$__uninitialized_fill_n@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@IV12@@std@@YIPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@PAV12@IABV12@ABU__false_type@0@@Z`  
  std. 12-byte outer stack fill introduces placement copies of the Ents vector via 006b6840. The neighboring typed 006b6e10 and 006b7130 cover the same CEnvironment priority channels. Retail takes unsigned count in EDX and has ret 8.
- 006b7290  `?push_back@?$vector@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@V?$allocator@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@@std@@@std@@QAEXABVCEnvironmentThemePriorityStack@NEnvironmentInternal@@@Z`  
  std. Fast path copies Ents through 006b6840 into the 12-byte end slot. The grow branch calls typed _M_insert_overflow 006b7130 for CEnvironment::PriorityStackChannels.
- 006bf500  `?Insert@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXABJABVCRegisteredMusicEntry@CMusicManager@@@Z`  
  one-pdb:FableWin. FableWin 02462a50. The input long and two wide strings followed by music data form the entry appended by the typed CArray pair push_back at 006bf410. The routine marks the map dirty.
- 006bf6a0  `??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z`  
  std. CMusicManager::RegisterMusic 006be080 calls this 24-byte pair sort. 006bf570 identifies the key, registered music entry and comparator used in the introsort phase before final insertion sort 006bf480.
- 006dd6c0  `??1CCreatureAction_ShowToSheatheTrophy@@UAE@XZ`  
  one-pdb:FableWin. FableWin 0249f230. The base destructor 006dd690 documents the unique +0xb5 then +0xa8 smart pointer teardown shared with ShowToSheatheTrophy. The two implicit destructors and paired deleting wrappers 006df7c0 and 006df8c0 are base first.
