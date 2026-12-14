# 005b9641

MASKED_EQUAL 1455/55/0

TEST_COMPILED

0 extra strong, 9 split operands, 13 pick-any findings, 22 full-index fixture owner names (15 frozen-registry names)

## Test definitions already present in the compiled-source index

- ??0?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QAE@ABV01@@Z
- ??0C3DAnimationBlendState@@QAE@XZ
- ??0C3DAnimationInterpolator@@QAE@ABVC3DAnimationBlendState@@0@Z
- ??0C3DOrientationInterpolator@@QAE@ABVCRightHandedSet@@0@Z
- ??0CBaseClass@@QAE@XZ
- ??0CCharString@@QAE@PBDJ@Z
- ??0CCompositeBlendDesc@@QAE@ABV0@@Z
- ??0CRightHandedSet@@QAE@ABVC3DVector@@0@Z
- ??1C3DAnimationBlendState@@UAE@XZ
- ??1CBaseClass@@UAE@XZ
- ??1CCharString@@QAE@XZ
- ??1CEnginePrimitive2DMorphedAnimatingMesh@@QAE@XZ
- ??_GCBaseClass@@UAEPAXI@Z
- ?Get@CGameDefinitionManager@@SIAAV1@XZ
- ?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z
- ?GetHiddenMaterialNames@CTCHeroAttachableAppearanceModifiers@@QBE_NAAV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@@Z
- ?GetInstance@CManager@NUISystem@@SIPAV12@XZ
- ?GetMeshesAndMorphSets@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@@Z
- ?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ
- ?erase@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@@Z
- ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@U32@ABU?$pair@$$CBJVCEnginePrimitiveHandle@@@2@@Z
- ?test@?$bitset@$0BBC@@std@@QBE_NI@Z

## Test definitions already in the frozen registry

- ??0?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QAE@ABV01@@Z
- ??0C3DAnimationBlendState@@QAE@XZ
- ??0C3DAnimationInterpolator@@QAE@ABVC3DAnimationBlendState@@0@Z
- ??0C3DOrientationInterpolator@@QAE@ABVCRightHandedSet@@0@Z
- ??0CBaseClass@@QAE@XZ
- ??0CCharString@@QAE@PBDJ@Z
- ??0CCompositeBlendDesc@@QAE@ABV0@@Z
- ??0CRightHandedSet@@QAE@ABVC3DVector@@0@Z
- ??1CBaseClass@@UAE@XZ
- ??1CCharString@@QAE@XZ
- ??1CEnginePrimitive2DMorphedAnimatingMesh@@QAE@XZ
- ??_GCBaseClass@@UAEPAXI@Z
- ?Get@CGameDefinitionManager@@SIAAV1@XZ
- ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@U32@ABU?$pair@$$CBJVCEnginePrimitiveHandle@@@2@@Z
- ?test@?$bitset@$0BBC@@std@@QBE_NI@Z

## Leaf operand splits

- 0070b460 ?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ => ?DrawGetEnvironment@@YIHPBE@Z
- 0070e650 ?GetInterpolatedMeshAnim@CAnimateThing@@QBEXAAVC3DAnimationBlendState@@M@Z => ?GetInterpolatedMeshAnim@CAnimateThing@@QAEXPAVC3DAnimationBlendState@@M@Z
- 00786870 ?GetPSkeletalMorph@CTCSkeletalMorph@@QBE?BV?$CCountedPointer@VC3DSkeletalMorph@@@@XZ => ?GetPSkeletalMorph@CTCSkeletalMorph@@QAE?AUCCountedPointer_CSkeletalMorph@@XZ
- 00a3c350 ?SetSkeletalMorph@C3DAnimationBlendState@@QAEXABV?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@@Z => ?SetSkeletalMorph@C3DAnimationBlendState@@QAEXABUCCountedPointer@@@Z
- 005ba765 ??$find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@0VCIsMeshInfoWithIndex@@@Z => _FableUmove_005ba765@4
- 005ba778 ??$find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@@Z => _FableUmove_005ba778@4
- 005bbfd6 ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z => ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z
- 005bbfd6 ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z => ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z
- 005bc2d7 ??1?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@QAE@XZ => ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z

## Pick-any non-EQ output

- NEQ 004118c0 8 ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z not referenced by the leaf
- NEQ 0041c830 18 ??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z not referenced by the leaf
- NEQ 0052e470 28 ?ConvertX@CUIScreenUnitConverter@NUISystem@@SIMM@Z not referenced by the leaf
- NEQ 0052e4d0 28 ?ConvertY@CUIScreenUnitConverter@NUISystem@@SIMM@Z not referenced by the leaf
- NEQ 0052e580 70 ?ConvertVector@CUIScreenUnitConverter@NUISystem@@SI?AVC2DVector@@V3@@Z LEAF-REFERENCED
- NEQ 004c2e90 27 ??1C3DAnimationInterpolator@@UAE@XZ not referenced by the leaf
- NEQ 00550a70 110 ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z not referenced by the leaf
- NEQ 004365b0 61 ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z LEAF-REFERENCED
- NEQ 0040f020 61 ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z LEAF-REFERENCED
- NEQ 004dd728 8 ??1?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@QAE@XZ not referenced by the leaf
- NEQ 004aba70 53 ?_M_erase@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCCharString@@@2@@Z not referenced by the leaf
- NEQ 004ac8f0 23 ??1?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE@XZ LEAF-REFERENCED
- NEQ 004ad460 25 ??0?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QAE@XZ LEAF-REFERENCED

## Leaf operand missing tree/literal identity

- ??$?0VC3DSkeletalMorph@@@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@ABV?$CCountedPointer@VC3DSkeletalMorph@@@@@Z
- ??$find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@@Z
- ??$find_if@PAVCMeshInfo@NGraphicAppearance@@VCIsMeshInfoWithIndex@@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@0VCIsMeshInfoWithIndex@@@Z
- ??0CEnginePrimitive2DMorphedAnimatingMesh@@QAE@_KKABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@2@ABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
- ??1?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@XZ
- ??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ
- ??1?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@QAE@XZ
- ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z
- ?GetMeshesAndMorphSets@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@@Z
- ?GetPSkeletalMorph@CTCSkeletalMorph@@QBE?BV?$CCountedPointer@VC3DSkeletalMorph@@@@XZ
- ?SetSkeletalMorph@C3DAnimationBlendState@@QAEXABV?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@@Z
- ?erase@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@@Z
- __real@bf800000
