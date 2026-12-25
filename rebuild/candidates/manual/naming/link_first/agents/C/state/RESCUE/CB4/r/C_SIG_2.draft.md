# C_SIG_2: functions with a wrong signature take the one of the PDBs, 56 landed rows

Account C kit (builder CB4), built from the edits of the draft kit SIG_2 of account A (agent ED1), cut again on today's text. Built at BASESHA. Gated at GATEDSHA. Four shared headers change, all add-only and off by default (item 2).

**Problem.** These landed functions had a signature that differs from Ego_r.pdb and FableWin.pdb: a pointer for a reference, a missing const, another access or another return type. Some had no real name. Correct callers could not find them.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Each function takes the PDB signature, together with its landed callers.** The functions for the scripted map brushes of `CMap` and `CWorldMap` use engine/CMap.h, engine/CWorldMap.h and engine/CScriptedMapBrush.h, with the switches that C_R3HDR_0 brought.

2. **The headers.** Each edit adds a declaration below a new switch. With the switch off the text is the text at HEAD, and no unit outside the kit sets a new switch.

| Header | New switch | Rows that set it |
|---|---|---|
| engine/CTCPhysicsBase.h | `FABLE_RETAIL_CTCPHYSICSBASE_SPHERESPHERE` | 0x00880800 |
| engine/CUserProfileManager.h | `FABLE_RETAIL_CUSERPROFILEMANAGER_GETASSIGNEDINPUT_REF` | 0x0064FB47 0x00651B04 0x00652FA4 |
| engine/CThingMapManager.h | `FABLE_RETAIL_CTHINGMAPMANAGER_INIT_REF` | 0x00507C30 |
| engine/CAIBrain.h | `FABLE_RETAIL_CAIBRAIN_FORCERESET_OUTPUT` | 0x0088BB60 |

3. **0x006194A0 uses engine/CTCInventoryMap.h** in place of its own marker and vector classes, so its name is `GFSerialiseVectorBinaryIn<CTCInventoryMap::CUIMiniMapMarker>` as in both PDBs.

4. **The vector transfers of `CBrainDef` and `CTCInventoryMap`.** 0x00619710 is `CPersistContext::TransferVector<CTCInventoryMap::CUIMiniMapMarker>` (Ego_r.pdb 0x006695E0, FableWin.pdb 0x020BEEC0); 0x00606300 calls it by this name already. It is the shared template of engine/CPersistContext.h now. 0x00614620 and 0x00467090 are the binary writers of the two vectors, 0x006194A0 and 0x0046712B the readers. 0x00467062 is the one-argument `TransferVector<CBrainBehaviour>`; the PDBs have only the form with a key, so the name is on the descriptive list with the same basis as the landed 0x00466B65. In 0x00466B37 `CBrainDef::Transfer` all three calls take the landed names.

5. **0x0088BB60 is `CAIBrain::ForceReset()`** (Ego_r.pdb 0x0082F910, FableWin.pdb 0x02803C30). It was a function of a stand-in class `CAIBrain_0088bb60` and uses engine/CAIBrain.h now.

6. **0x00A5C300 `GFClear4DVectors`** passes its reference parameter to the shared macro `GF_SSE_CLEAR_4D_VECTORS`. The macro and the header do not change.

7. **Two local classes have their PDB names.** 0x006B7760 `CGameMap::CGameMap` and 0x008F63C0 `CHeightMap::CHeightMap` take a `const CGameMapInit&` and a `const CHeightMapInit&`. No shared header has these two classes, so the rows keep a model with the members that they read.

8. **Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only; twice `none` marks a descriptive name (DESCRIPTIVE.tsv). `*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x00408C90 | `?GetAssignedInputForAction@CUserProfileManager@@QAE_NW4EGameAction@@_NPAVCActionInputControl@@@Z` | `?GetAssignedInputForAction@CUserProfileManager@@QAE_NW4EGameAction@@_NAAVCActionInputControl@@@Z` | 0x00408FB0 | 0x01886460 | 0x0064FB47*, 0x00651B04*, 0x00652FA4*, at 0x004912B8?, at 0x004912D2? |
| 0x00467062 | `?TransferBinary_00467062@CPersistContext@@QAEXPAUSValue@@@Z` | `??$TransferVector@VCBrainBehaviour@@@CPersistContext@@QAEXAAV?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@@Z` | none | none | at 0x00466B50? |
| 0x00467090 | `??$GFSerialiseVectorBinaryOut@VCBrainBehaviour@@@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@VCBrainBehaviour@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@VCBrainBehaviour@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@@Z` | 0x00469676 | 0x019C692A | 0x00467062* |
| 0x0046712B | `??$GFSerialiseVectorBinaryIn@VCBrainBehaviour@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$vector@VCBrainBehaviour@@@std@@@Z` | `??$GFSerialiseVectorBinaryIn@VCBrainBehaviour@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@@Z` | 0x0046A61E | 0x019C6A22 | 0x00467062* |
| 0x004671CA | `?TransferBinaryIn@?$CPersistTraits@VCBrainBehaviour@@@@QAEXPAVCMemoryDataInputStream@@PAVCBrainBehaviour@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCBrainBehaviour@@@@QAEXAAVCMemoryDataInputStream@@AAVCBrainBehaviour@@@Z` | 0x004696FB | 0x019C6B27 | 0x0046712B* |
| 0x004EA2C9 | `?TransferBinaryIn@?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAEXPAVCDataInputStream@@PAVCReplaceableMeshes@NGraphicAppearance@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAEXAAVCMemoryDataInputStream@@AAVCReplaceableMeshes@NGraphicAppearance@@@Z` | 0x00502FB6 | 0x01C12A58 | at 0x004EA259? |
| 0x00614620 | `??$GFSerialiseVectorBinaryOut@UCUIMiniMapMarker@@@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@UCUIMiniMapMarker@@@std@@@Z` | `??$GFSerialiseVectorBinaryOut@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` | 0x006656A0 | 0x020CF070 | 0x00619710* |
| 0x00614AF0 | `?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXPAVCMemoryDataInputStream@@PAVCUIMiniMapMarker@CTCInventoryMap@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCMemoryDataInputStream@@AAVCUIMiniMapMarker@CTCInventoryMap@@@Z` | 0x00665850 | 0x020CF380 | 0x006194A0* |
| 0x006194A0 | `??$GFSerialiseVectorBinaryIn@UCUIMiniMapMarker@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$vector@UCUIMiniMapMarker@@@std@@@Z` | `??$GFSerialiseVectorBinaryIn@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` | 0x006693D0 | 0x020CF1E0 | 0x00619710* |
| 0x00619710 | `??$Transfer@UCUIMiniMapMarker@@@CPersistContext@@QAEXPBDAAU?$vector@UCUIMiniMapMarker@@@@@Z` | `??$TransferVector@VCUIMiniMapMarker@CTCInventoryMap@@@CPersistContext@@QAEXPBDAAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z` | 0x006695E0 | 0x020BEEC0 | 0x00606300+ |
| 0x00637980 | `?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@QAEXPAUCMapwhoCell@@PAUCMapwhoNode@@@Z` | `?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@IAEXAAVCThingMapCell@2@AAVCMapwhoNode@2@@Z` | 0x00678430 | 0x02221DB0 | 0x00637A10* |
| 0x00638540 | `?Init@CThingMapManager@NThingMap@@QAEXPAVCWorld@@J@Z` | `?Init@CThingMapManager@NThingMap@@QAEXAAVCWorld@@J@Z` | 0x00679180 | 0x0221F420 | 0x00507C30* |
| 0x00663510 | `?InitialiseMovementSpeed@CThingCreatureBase@@QAEXAAMABVCCharString@@@Z` | `?InitialiseMovementSpeed@CThingCreatureBase@@IBEXAAMABVCCharString@@@Z` | 0x0053E450 | 0x01D8C490 | 0x006A9A00*, 0x006A9B70*, 0x006A9BC0*, 0x00830DD0* |
| 0x0067F810 | `?SetPPrimitiveFromType@CPhysicalPrimitiveInit@@QAE_NJ@Z` | `?SetPPrimitiveFromType@CPhysicalPrimitiveInit@@QAE_NW4EPhysicalPrimitiveType@NHitLocations@@@Z` | 0x006B0C30 | 0x01F990A0 | 0x0067F870* |
| 0x0067F870 | `?TransferBinaryIn@?$CPersistTraits@VCPhysicalPrimitiveInit@@@@QAEXPAVCDataInputStream@@PAVCPhysicalPrimitiveInit@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCPhysicalPrimitiveInit@@@@QAEXAAVCMemoryDataInputStream@@AAVCPhysicalPrimitiveInit@@@Z` | 0x006B0C90 | 0x01F99210 | at 0x0045886D? |
| 0x006859F0 | `?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXPAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z` | `?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z` | 0x00593AD0 | 0x01F4E880 | 0x006859B0* |
| 0x006B7760 | `??0CGameMap@@QAE@PAVCWorld@@PAVCMap@@ABVC2DCoordI@@@Z` | `??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z` | 0x006F38E0 | 0x0249FC00 | 0x0081EE00* |
| 0x006C78F0 | `?TransferOut@?$CPersistTraits@U?$pair@JPAVCOpinionDeed@@@std@@@@QBEXAAVCPersistContext@@AAVCCharString@@PBU?$pair@JPAVCOpinionDeed@@@std@@@Z` | `?TransferOut@?$CPersistTraits@U?$pair@JPAVCOpinionDeed@@@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JPAVCOpinionDeed@@@std@@@Z` | none | 0x01F33F30 | at 0x006C78D7? |
| 0x0081E7B0 | `?GetMemoryFootprint@CMap@@QAEJXZ` | `?GetMemoryFootprint@CMap@@QBEJXZ` | 0x00679570 | 0x0222E220 | none |
| 0x0081E960 | `?GetScriptedMapBrush@CMapBrushList_0081e960@@QAEPAUCModeBlock@@ABVCCharString@@@Z` | `?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z` | 0x0067B5E0 | 0x0222FDF0 | 0x00820AB0*, 0x00820B80*, data 0x00C077E4 |
| 0x008203A0 | `?ApplyScriptedMapBrushUpdate@CMap@@QAEXMPAVCScriptedMapBrush@@@Z` | `?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z` | 0x0067A740 | 0x0222EA40 | 0x00820AB0*, 0x00820B80* |
| 0x008803E0 | `?HasSphereSphereCollidedAt@CTCPhysicsBase@@QBE_NPBV1@ABVC3DVector@@PAVCPhysicsCollideResponse@@@Z` | `?HasSphereSphereCollidedAt@CTCPhysicsBase@@IBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z` | 0x008C1580 | 0x02ACFDB0 | 0x00880510*, 0x00880730*, 0x00880800* |
| 0x00880510 | `?HasSphereSphereCollidedAt@CTCPhysicsBase@@QBE_NABV1@ABVC3DVector@@1AAVCPhysicsCollideResponse@@@Z` | `?HasSphereSphereCollidedFromTo@CTCPhysicsBase@@IBE_NABV1@ABVC3DVector@@1AAVCPhysicsCollideResponse@@@Z` | 0x008C16F0 | 0x02ACFEC0 | none |
| 0x00880800 | `?HasCollidedWithThingAt@CTCPhysicsBase_Methods@@QAE_NPAU1@ABVC3DVector@@1@Z` | `?HasCollidedWithThingAt@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z` | 0x008C1870 | 0x02ACFC50 | data 0x0125D430, data 0x01265F68, data 0x012660F0, data 0x012662D8, data 0x01266480, data 0x01269AD8, data 0x012AE354, data 0x012AE754 |
| 0x0088BA40 | `?ForceReset@CAIBrain@@QAE_NPAVCBrainOutput@@@Z` | `?ForceReset@CAIBrain@@QAE_NAAVCBrainOutput@@@Z` | 0x0082F6B0 | 0x02803CA0 | 0x008326A0*, 0x0088BB60* |
| 0x0088BB60 | `?ForceResetWithOutput@CAIBrain_0088bb60@@QAEXXZ` | `?ForceReset@CAIBrain@@QAEXXZ` | 0x0082F910 | 0x02803C30 | 0x006D5AB0+, 0x0088BBB0+ |
| 0x008F63C0 | `??0CHeightMap@@QAE@PAVCWorld@@PAVCMap@@ABUSHeightMapSize@@@Z` | `??0CHeightMap@@QAE@AAVCWorld@@AAVCMap@@ABVCHeightMapInit@@@Z` | 0x00854280 | 0x029E2430 | 0x0081ED90* |
| 0x0091DB50 | `?GetEnemy@CAIStateGroup_EnemyCreatureBase@@QAEPAVCThing@@XZ` | `?GetEnemy@CAIStateGroup_EnemyCreatureBase@@IBEPAVCThingCreatureBase@@XZ` | 0x00940B30 | 0x02B87520 | 0x0091DD30*, at 0x0095A2C7? |
| 0x009E7F00 | `?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXPAVCPersistContext@@PAVCCharString@@PAVC2DVector@@@Z` | `?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVC2DVector@@@Z` | 0x00B39C80 | 0x0309D5A0 | 0x0040FA20*, 0x00800430* |
| 0x009F1650 | `?AddEvent@CGameEventPackage@@QAEXABVCGameEvent@@@Z` | `?AddEvent@CGameEventPackage@@QAEXPBVCGameEvent@@@Z` | 0x00B452B0 | 0x030A0A10 | 0x004AE9A0+, 0x004AEAA0+, at 0x009F1B55? |
| 0x00A5C300 | `?GFClear4DVectors@NVectorMath@@YAXPAVC4DVector@@KPBV2@@Z` | `?GFClear4DVectors@NVectorMath@@YAXPAVC4DVector@@KABV2@@Z` | 0x00BD6A60 | 0x03315220 | at 0x0098B7A2?, at 0x00AE0E99?, at 0x00BB1FAC? |

9. **8 rows use more shared headers**, with switches that exist already, or those of the headers in item 2, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CTCInventoryMap.h | 2: 0x00614620 0x006194A0 |
| engine/CPersistContext.h, fable_compiler.h | 1: 0x00467062 |
| engine/CPersistContext.h, engine/CTCInventoryMap.h | 1: 0x00619710 |
| engine/C2DCoordI.h, engine/C2DExtentsI.h, engine/NThingMap_CThingMap.h | 1: 0x00637980 |
| engine/CMap.h, engine/CScriptedMapBrush.h, fable_string.h | 1: 0x0081E960 |
| engine/CAIBrain.h | 1: 0x0088BB60 |
| engine/CGameScriptInterface.h, engine/CWorld.h, engine/CWorldMap.h | 1: 0x0088F480 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. Callee names that keep a landed spelling different from the PDBs, as at HEAD: 0x0099BF30, 0x009F4C60, 0x0088BAC0 and 0x006D5A90.

**Rows (56)**


**Own functions.** All 56 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** The two-argument `resize` 0x00619050, the one-argument `resize` 0x00619220 and 0x006193B0 of the same marker vector keep their stand-in own names, as at HEAD. 0x006194A0 calls 0x00619220 by its PDB name.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: signatures of the PDBs for 56 rows of maps, input, brain and persistence (C_SIG_2)`
- Body: `Landed functions of the map, input, brain, movement and persistence classes take the signature of Ego_r.pdb and FableWin.pdb together with their landed callers. Four shared headers get declarations behind new switches that are off by default.`
