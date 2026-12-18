# CXD_C10_HeapOperations_1

Base: 5fc203b12f477b261d371ed4047b6007dff2ca87

The pending checker accepted 20 decisions. The base tracker showed these records open. These decisions need coordinated ports of shared STLport algorithm declarations and their typed callers. There is no staged code or gate claim.

## Integration
 
The 006fcb30 name is in the Codex assignment ledger. The physical row is shared by A and B. Neither its source nor its test is staged here.

Use STLport's four-argument template for each heap helper. The first argument is an iterator and the second is the distance type. Preserve the signed int distance and use the comparator type identified by the typed caller. Reconcile the proxy names in the adjustment and push rows together. In particular, the two 64-bit-keyed navigation heaps have different payloads despite their equal stride.

Use the existing 0088c7c0 spelling from the P4B_R22C binder addition. The unsigned comparator at 009d3040 uses the class nested inside CBankFile. The accepted make_heap spelling at 009d3cf0 and the PDB identify that scope. For sound records, retain the comparator used by both make_heap and sort_heap. The two insertion functions share the element and comparator declarations of their corresponding sort chains.

## Decisions

- **006b9000**  `??$__push_heap@PAU?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@std@@YIXPAU?$pair@KV?$CCountedPointer@VCFaction@@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@Z`  
  006b9f10 to 006b9000. The typed push binding fixes the template arguments. The counted value is CFaction. This specialization uses an unsigned long key.
- **006fb9c0**  `??$__push_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z`  
  006fd1e0 to 006fcea0 to 006fcb90 to 006fbd60 to 006fb9c0. The typed introsort loop fixes the key comparator and element. The unsigned key maps to CSmallVector<NAnimationEvents::CEvent,32>.
- **006fbd60**  `??$__adjust_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z`  
  006fd1e0 to 006fcea0 to 006fcb90 to 006fbd60 to 006fb9c0. The typed introsort loop fixes the key comparator and element. The unsigned key maps to CSmallVector<NAnimationEvents::CEvent,32>.
- **006fcb30**  `??$__insertion_sort@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z`  
  006fd380 to 006fce50 to 006fcb30. The same sort calls typed introsort at 006fd1e0. The unsigned key maps to CSmallVector<NAnimationEvents::CEvent,32>.
- **00776750**  `??$__push_heap@PAJHJU?$less@J@std@@@std@@YIXPAJHHJU?$less@J@0@@Z`  
  00776e50 to 00776750. The typed push binding fixes the template arguments. Use long values and std::less<long>. Reconcile the alternate _Push_heap spelling at 00777ee0.
- **00825270**  `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@Z`  
  00826200 to 00825b80 to 00825270. The push shares the element, distance and comparator types of __adjust_heap. The counted object is CContainmentVolume.
- **00828160**  `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z`  
  00828fe0 to 00828dc0 to 00828160. The push shares the element, distance and comparator types of __adjust_heap. The counted object is CRegionConnectionNode.
- **0088c7c0**  `??$__push_heap@PAU?$pair@JPAVCAIStateGroupBase@@@std@@HU12@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@HHU10@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z`  
  0088ca20 to 0088c7c0. The typed push binding fixes the template arguments. CAIStateGroupBase pointers are ordered by descending long keys. Preserve the P4B_R22C binder addition and apply its spelling to self.
- **00992940**  `??$__push_heap@PAU?$pair@JVCSoundBankRecord@@@std@@HU12@UCSoundBankEntryLess@@@std@@YIXPAU?$pair@JVCSoundBankRecord@@@0@HHU10@UCSoundBankEntryLess@@@Z`  
  00992e20 to 00992b80 to 00992940. The push shares the element, distance and comparator types of __adjust_heap. The make_heap caller and sort_heap at 00993130 agree on CSoundBankRecord. Use their established CSoundBankEntryLess comparator as in 00993420.
- **009d3040**  `??$__push_heap@PAKHKVCompareDataOffset@CBankFile@@@std@@YIXPAKHHKVCompareDataOffset@CBankFile@@@Z`  
  009d3cf0 to 009d3750 to 009d3040. The push shares the element, distance and comparator types of __adjust_heap. Ego_r 00b1a300 identifies CBankFile::CompareDataOffset. Use the nested class in make_heap, preserving the unsigned long indices.
- **00a31380**  `??$__push_heap@PAU?$pair@KVC3DHelperPoint@@@std@@HU12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@HHU10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z`  
  00a34b00 to 00a342f0 to 00a338c0 to 00a32440 to 00a31380. The typed introsort loop fixes the key comparator and element. The 20-byte record pairs an unsigned key with C3DHelperPoint.
- **00a32440**  `??$__adjust_heap@PAU?$pair@KVC3DHelperPoint@@@std@@HU12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@HHU10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z`  
  00a34b00 to 00a342f0 to 00a338c0 to 00a32440 to 00a31380. The typed introsort loop fixes the key comparator and element. The 20-byte record pairs an unsigned key with C3DHelperPoint.
- **00a33780**  `??$__linear_insert@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z`  
  00a34720 to 00a340f0 to 00a33780. The typed insertion sort binds the same helper-point pair as 00a34b00. The 20-byte record pairs an unsigned key with C3DHelperPoint.
- **00a586d0**  `??$__push_heap@PAMHMU?$less@M@std@@@std@@YIXPAMHHMU?$less@M@0@@Z`  
  00a5a580 to 00a586d0. The typed push binding fixes the template arguments. The typed adjustment uses float values and std::less<float>.
- **00a6b1e0**  `??$__push_heap@PAU?$pair@KK@std@@HU12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@HHU10@U?$less@U?$pair@KK@std@@@0@@Z`  
  00a6b780 to 00a6b4f0 to 00a6b1e0. The push shares the element, distance and comparator types of __adjust_heap. The comparator orders pairs of two unsigned longs lexicographically.
- **00a7d6f0**  `??$__push_heap@PAU?$pair@_K_N@std@@HU12@V?$CKeyPairCompareLess@_K_N@@@std@@YIXPAU?$pair@_K_N@0@HHU10@V?$CKeyPairCompareLess@_K_N@@@Z`  
  00a80100 to 00a7f0f0 to 00a7d6f0. The push shares the element, distance and comparator types of __adjust_heap. The pop_heap helper uses unsigned 64-bit keys and bool values. The old node-pointer label belongs to the separate selection at 00a7d7a0.
- **00a7d7a0**  `??$__push_heap@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@HU12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@HHU10@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z`  
  00a81e80 to 00a7f1a0 to 00a7d7a0. The push shares the element, distance and comparator types of __adjust_heap. The sort_heap helper uses unsigned 64-bit keys and CANavQuadTreeNode pointer values.
- **00a801a0**  `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@Z`  
  00a81170 to 00a801a0. The typed push binding fixes the template arguments. Use CCountedPointer<CNavConnectorNode> with a signed long key.
- **00ae9b00**  `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z`  
  00ae9df0 to 00ae9b00. The typed push binding fixes the template arguments. Use CCountedPointer<NParticleEngine::CParticleEmitter> with a signed long key.
- **00cb93e0**  `??$__push_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@HU12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@HHU10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z`  
  00cbaab0 to 00cb9fa0 to 00cb93e0. The push shares the element, distance and comparator types of __adjust_heap. Use the CPersistInfo value nested in NScript::CRuntimeScriptedEntityPersist with unsigned 64-bit keys.

## LEFT

The 008700a0 introsort loop lacks the payload type. The map insert at 0086f600 and sort at 008701d0 establish only the key and stride.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 008700a0  CXD_C11_VectorMaps_1 (proposal only).
