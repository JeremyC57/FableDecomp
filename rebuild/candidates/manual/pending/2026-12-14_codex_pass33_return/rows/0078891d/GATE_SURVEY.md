# 0078891d

MASKED_EQUAL 466/16/0

TEST_COMPILED

0 extra strong, 3 split operands, 4 pick-any findings, 10 full-index fixture owner names (3 frozen-registry names)

## Test definitions already present in the compiled-source index

- ??$transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@std@@VCGetThingFromIntelligentPointer@?A0x6ab33fb6@@@std@@YI?AV?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@0@PAV?$CIntelligentPointer@VCThing@@@@0V10@VCGetThingFromIntelligentPointer@?A0x6ab33fb6@@@Z
- ??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z
- ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z
- ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ
- ?GetPos@CThing@@QBEABVC3DVector@@XZ
- ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ
- ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z
- ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
- ?ProcessPossibleStrike@CTCMeleeTrap@@AAEXMMABU?$pair@VC3DVector@@V1@@std@@0AAVCThing@@@Z
- ?test@?$bitset@$0BBC@@std@@QBE_NI@Z

## Test definitions already in the frozen registry

- ??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z
- ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z
- ?test@?$bitset@$0BBC@@std@@QBE_NI@Z

## Leaf operand splits

- 0076ea60 ?GetAllTrailsLastWeaponTrailPoints@CTCWeaponTrail@@QBEXAAV?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@@Z => ?GetAllTrailsLastWeaponTrailPoints@CTCWeaponTrail@@QBEXAAVCPointPairVectorVector@@@Z
- 0078971d ??$GetAllThingsInRoughArea@VCThingGameObject@@V?$vector@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@V?$CFilter_Bind4@VCThingFilter_IsNotList@@VCThingFilter_IsAbleToBeAttacked@?A0x1cf7a899@@V?$unary_negate@VCThingFilter_HasTC@@@std@@VCThingFilter_IsAffectedByTraps@3@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind4@VCThingFilter_IsNotList@@VCThingFilter_IsAbleToBeAttacked@?A0x1cf7a899@@V?$unary_negate@VCThingFilter_HasTC@@@std@@VCThingFilter_IsAffectedByTraps@3@@@AAV?$vector@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@@Z => ?GetAllThingsInRoughArea@CThingSearchTools_Calls@@QBEXABVC2DBoxI@@ABUFilters@@AAUThingVector@@@Z
- 007898cc ??1?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@QAE@XZ => ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z

## Pick-any non-EQ output

- NEQ 00405ba0 35 ?__copy_trivial@std@@YIPAXPBX0PAX@Z not referenced by the leaf
- NEQ 004118c0 8 ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z not referenced by the leaf
- NEQ 006a80a0 17 ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z not referenced by the leaf
- NEQ 0049c370 137 ?_M_insert_overflow@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@IAEXPAPBVCThing@@ABQBV3@ABU__true_type@2@I_N@Z not referenced by the leaf

## Leaf operand missing tree/literal identity

- ??$GetAllThingsInRoughArea@VCThingGameObject@@V?$vector@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@V?$CFilter_Bind4@VCThingFilter_IsNotList@@VCThingFilter_IsAbleToBeAttacked@?A0x1cf7a899@@V?$unary_negate@VCThingFilter_HasTC@@@std@@VCThingFilter_IsAffectedByTraps@3@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind4@VCThingFilter_IsNotList@@VCThingFilter_IsAbleToBeAttacked@?A0x1cf7a899@@V?$unary_negate@VCThingFilter_HasTC@@@std@@VCThingFilter_IsAffectedByTraps@3@@@AAV?$vector@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@@Z
- ??$transform@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@2@VCGetThingFromIntelligentPointer@?A0x1cf7a899@@@std@@YI?AV?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@0@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@0V10@VCGetThingFromIntelligentPointer@?A0x1cf7a899@@@Z
- ??$transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@std@@VCGetThingFromIntelligentPointer@?A0x1cf7a899@@@std@@YI?AV?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@0@PAV?$CIntelligentPointer@VCThing@@@@0V10@VCGetThingFromIntelligentPointer@?A0x1cf7a899@@@Z
- ??1?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@QAE@XZ
- ?GetAllTrailsLastWeaponTrailPoints@CTCWeaponTrail@@QBEXAAV?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@@Z
- ?ProcessPossibleStrike@CTCMeleeTrap@@AAEXMMABU?$pair@VC3DVector@@V1@@std@@0AAVCThing@@@Z
