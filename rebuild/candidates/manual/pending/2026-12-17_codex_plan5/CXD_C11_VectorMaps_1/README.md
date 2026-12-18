# CXD_C11_VectorMaps_1

Base: 56a0fbad14988c3d2750b8f6ebd30d756e13ab03

The pending checker accepted 22 decisions. This is a decisions-only set for shared algorithm and game class models. The base tracker showed the selected addresses open. No source changes or gate claims are included.

## Superseded hold

The decision at 008700a0 supersedes its LEFT entry in CXD_C10_HeapOperations_1. The sort at 008701d0 splits into the introsort loop and the final insertion path. The former reaches the typed partial sort at 0086feb0. The latter reaches 0086f090. Both identify pairs of EExpressionType and CExpressionSet::CEntry. CCreatureDef transfer at 00675e20 and the Add model at 0086f600 corroborate the type. The previous eight-byte payload stand-in can be removed.

## Integration

- Coordinate the B-shared CVectorMap wrappers, including 00870230, with the algorithm bodies. Use the typed Sort declarations and reconcile the old GUI transfer proxies.
- Use the PDB GetRandomExpression declaration. At 00729410 the result selects the animation and the generator receives the world seed by reference. At 0086f510 the last word of the selected entry is the animation index. The previous CThing pointer getter misidentified that word. The existing LowerBound at 0086f180 provides the matching retail return type for UpperBound. This is a shared lane B caller.
- Use the complete CMorphSetSkeletalMorph type for both vector helpers and update their caller 0086d370. The worker at 0086d4a0 illustrates the nested class and mutable input signature for the texture variant.
- The CThingComponentSet constructor and mouse input list destructor require shared game declarations. Preserve the nine-byte stride for the component entry.

## Decisions

- **0081e170**  `?Sort@?$CVectorMap@W4EHeroMorphType@@VCEntry@CParticleMorphs@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@@QAEXXZ`  
  0081e170 to 0081e090 to 0081dc80. The typed algorithm fixes EHeroMorphType to CParticleMorphs::CEntry. The wrapper sorts and resets Dirty. one-PDB (FableWin 027bbd90).
- **0086a7f0**  `??$__push_heap@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z`  
  0086b5c0 to 0086b070 to 0086a7f0. Use the element and comparator of the typed heap adjustment for CRandomAppearanceMorph::CSkeletalMorph.
- **0086ab10**  `??$__uninitialized_copy@PAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@PAV123@@std@@YIPAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@PAV123@00ABU__false_type@0@@Z`  
  0086b900 to 0086d370 to 0086ab10. Both 0086b900 and 0086d7d0 bind vector<CMorphSetSkeletalMorph>. Use the mutable iterators of the corresponding texture vector copy at 0086d4a0 and the false-type tag.
- **0086ab50**  `??$__uninitialized_fill_n@PAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@IV123@@std@@YIPAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@PAV123@IABV123@ABU__false_type@0@@Z`  
  0086b900 to 0086d370 to 0086ab50. Both 0086b900 and 0086d7d0 bind vector<CMorphSetSkeletalMorph>. Use the mutable iterators of the corresponding texture vector copy at 0086d4a0 and the false-type tag.
- **0086c620**  `??$__linear_insert@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0U10@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z`  
  0086bb60 to 0086dd80 to 0086c830 to 0086c620. Linear insertion takes a skeletal morph pair by value. The compressor label is propagated.
- **0086c830**  `??$__insertion_sort@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z`  
  0086bb60 to 0086dd80 to 0086c830. The skeletal morph sort names the long key and CSkeletalMorph.
- **0086cff0**  `??$__final_insertion_sort@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z`  
  0086bc10 to 0086dd20 to 0086cff0. The texture morph sort names the unsigned key and CTextureMorph.
- **0086de70**  `?Sort@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QAEXXZ`  
  0086de70 to 0086dd20. The typed algorithm fixes unsigned long to CRandomAppearanceMorph::CTextureMorph, typed sort caller 0086bc10. The wrapper sorts and resets Dirty. one-PDB (FableWin 0289f820).
- **0086f100**  `??$__push_heap@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@HU12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@HHU10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z`  
  0086feb0 to 0086f450 to 0086f100. Use the element and comparator of the typed heap adjustment for CExpressionSet::CEntry.
- **0086f1e0**  `?UpperBound@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QBEPBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@ABW4EExpressionType@@@Z`  
  0086f510 to 0086f1e0. FableWin 028addf0 identifies UpperBound. Match the retail const pair pointer of LowerBound at 0086f180. The two searches operate on the same 12-byte entries.
- **0086f510**  `?GetRandomExpression@CExpressionSet@@QBEJW4EExpressionType@@AAK@Z`  
  00729410 to 0086f510. CTCCreatureExpression passes the expression type and world seed. Return the entry animation index at +8. The two bound queries select the equal range. PDB matches Ego_r 0085a4b0, FableWin 028ad7d0.
- **0086fac0**  `??$__insertion_sort@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z`  
  008701d0 to 0086fe60 to 0086fac0 to 0086f090. The unguarded insert identifies CExpressionSet::CEntry by its own key and animation index.
- **0086fe60**  `??$__final_insertion_sort@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z`  
  008701d0 to 0086fe60 to 0086fac0 to 0086f090. The unguarded insert identifies CExpressionSet::CEntry by its own key and animation index.
- **008700a0**  `??$__introsort_loop@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@HV?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@00HV?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z`  
  008700a0 to 0086feb0 to 0086f450. The partial sort names the expression pair. This resolves the earlier stride-only evidence in the caller 0086f600.
- **00870230**  `?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ`  
  00870230 to 008701d0 to 008700a0 to 0086feb0. The typed algorithm fixes EExpressionType to CExpressionSet::CEntry. The wrapper sorts and resets Dirty. one-PDB (FableWin 028ae470).
- **008702d0**  `??0CEntry@CThingComponentSet@@QAE@XZ`  
  00870480 to 00870370 to 008702d0. CThingComponentSet::Add grows the packed nine-byte CEntry vector. Ego_r 0085b130 identifies the resize specialization. The constructor initializes Name, DriverType and Override. one-PDB (FableWin 01940240).
- **00874cc0**  `??1?$_List_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ`  
  00874e70 to 00874cc0. The deleting destructor passes CPCMouseLook +0xa4, MouseInputs in the constructor at 00874e00. The list owns C2DVector values and this destructor also frees the sentinel.
- **0088d1b0**  `?Sort@?$CVectorMap@JPAVCAIStateGroupBase@@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@@QAEXXZ`  
  0088d1b0 to 0088d130. The typed algorithm fixes long to CAIStateGroupBase pointers with greater comparator, typed sort caller 0088bf30. The wrapper sorts and resets Dirty. one-PDB (FableWin 02806820).
- **009b91d0**  `?Sort@?$CVectorMap@VCCharString@@KV?$CKeyPairCompareLess@VCCharString@@K@@@@QAEXXZ`  
  009b91d0 to 009b8ef0. The typed algorithm fixes CCharString to unsigned long, typed sort caller 00ae3c30. The wrapper sorts and resets Dirty. one-PDB (FableWin 0306a370).
- **00a73790**  `?Sort@?$CVectorMap@VCCharString@@VC3DDummyObject@@V?$CCompareString@VC3DDummyObject@@@@@@QAEXXZ`  
  00a73790 to 00a73600. The typed algorithm fixes CCharString to C3DDummyObject with CCompareString, typed sort caller 00a6d0e0. The wrapper sorts and resets Dirty. one-PDB (FableWin 030f9a40).
- **00a84ff0**  `?Sort@?$CVectorMap@JV?$CCountedPointer@VCNavConnectorNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@@QAEXXZ`  
  00a84ff0 to 00a84cf0. The typed algorithm fixes long to CCountedPointer<CNavConnectorNode>, typed sort caller 00a7a650. The wrapper sorts and resets Dirty. one-PDB (FableWin 032a0490).
- **00af3bf0**  `?Sort@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@@QAEXXZ`  
  00af3bf0 to 00af3b70 to 00af3aa0. The typed algorithm fixes CCharString to NParticleEngine::CRegisteredPSCInfo. The wrapper sorts and resets Dirty. one-PDB (FableWin 02f10d40).

## LEFT

Twelve records lack an independently identified specialization. The 008bd5e0 through 008bd7c0 cluster had no direct retail call, jump, or absolute address reference. See LEFT.tsv.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 005f9eea  CXD_D12_InventoryComponents_1 (proposal only).
