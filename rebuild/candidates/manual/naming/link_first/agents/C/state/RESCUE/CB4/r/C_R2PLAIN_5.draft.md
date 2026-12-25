# C_R2PLAIN_5: 79 landed rows take the names of STLport and of the PDBs

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_5). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** Rows and their callers had stand-in names, such as `ListPushFrontWrapper_00660553`, `CRetailVector_00a5e6a0` and `SKeyedRecord20`. Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **0x00F334C0 is `CPersistContext_TransferableVector<CDefString>::Resize(long)`**, private virtual in the PDBs. The name at HEAD was `_Umove_EWeaponClass`.

2. **0x0059B5C2 is `NUISystem::CFrontEndManager::ProcessEvent(EEvent)`**, virtual. The name at HEAD was `Update(int)`.

3. **0x007ECE60 is `CTCCarriedActionUseBase::OnActionUseInHand(CThing&)`**. The name at HEAD was `vfunc_32`.

4. **Eleven members of `CSoundManagerLH`, the def classes and `CMap` are virtual**, as the PDBs and the class tables have them; the names at HEAD said not virtual, or were free functions. They are 0x00A3E350, 0x00A3EB60, 0x00A3EC30, 0x00A3E330, 0x00A3E380, 0x00A3EBF0, 0x0044C549, 0x0044C599, 0x0044C6AB, 0x00453178 and 0x00827870. 0x00A3EB60 and 0x00A3ECB0 use the interface class `CASoundEmitter`, 0x00A3EC30 and 0x00A3EBF0 a handle of type `unsigned long`.

5. **0x004E069F, 0x006AF790, 0x007F76E0 and 0x00BDDD10** are virtual members of `CShopItemDef`, `CTCPhysicsBase`, `CTCActivationReceptorBase` and `CLocalDetailCacheMap::CQuadTreeElement`. 0x00686AA0 is `CTCBase::Serialise(CPersistContext&, bool)`. 0x00B3B240 is private and takes a `CEngineMemoryInit`. 0x0069E870 is a protected member of `NDisplayView::CView3DBase`.

6. **Three `push_back` functions** 0x00660553, 0x006605BB and 0x00660FC9, and the `insert` 0x0065FD5E, are members of `list<...>`. At HEAD they were "push front" wrappers.

7. **Tree functions of eight maps and sets** (0x00429CFB to 0x005BB066, 0x0083B120) come from stlport/fable_map.h with the element type of the map that calls them. 0x00450774 had the name `LTextTreeWalkThrough::BuildTreeArray`; it is `_Rb_tree<ECombatCreatureType, ...>::_M_erase`.

8. **The two `resize` homes 0x00A5E6A0 and 0x00BAC990** get their element types from their callers 0x00A5D7C0 and 0x00BAC320, which are in the kit.

9. **58 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CTCHeroMorph.h, engine/CThing.h | 6: 0x0081AA50 0x0081B730 0x0081B910 0x0081BAD0 0x0081C670 0x0081D450 |
| stlport/fable_containers.h | 5: 0x00A5E6A0 0x00BAC990 0x005156D0 0x00A5D7C0 0x00BAC320 |
| stlport/fable_map.h | 5: 0x00450774 0x004DBA62 0x0057F906 0x005BA9F9 0x005BACBD |
| fable_string.h | 4: 0x0044C549 0x0044C599 0x00453178 0x0044C6AB |
| engine/CVectorMap.h, stlport/fable_containers.h | 3: 0x00827710 0x00828160 0x00828DC0 |
| engine/CCountedPointer.h, engine/CVectorMap.h, stlport/fable_containers.h | 2: 0x00827350 0x00827830 |
| engine/CRuntimeScriptedEntityPersist.h | 1: 0x00CB97B0 |
| engine/CGamePlayerInterface.h, engine/CVectorMap.h, stlport/fable_containers.h | 1: 0x00448950 |
| engine/CEngineSubPrimitiveRenderer.h, engine/CVectorMap.h, stlport/fable_containers.h | 1: 0x00B852F0 |
| engine/CCompositeSurfaceInfo.h, engine/CVectorMap.h, stlport/fable_containers.h | 1: 0x00BEE990 |
| engine/CTCBase.h | 1: 0x00686AA0 |
| engine/CWorld.h | 1: 0x006AF790 |
| engine/CFaction.h | 1: 0x006BAA40 |
| engine/CEngineStaticMapFileBlockManager.h | 1: 0x00BDE160 |
| engine/CFrontEndManager.h | 1: 0x0059B5C2 |
| engine/C3DVector.h, engine/CArray.h, engine/CCountedPointer.h, stlport/fable_map.h | 1: 0x00AD7400 |
| engine/CLevelScriptBase.h | 1: 0x00CFAD30 |
| engine/CCountedPointer.h, stlport/fable_containers.h | 1: 0x00669DF0 |
| engine/CCountedPointer.h, engine/CLevelScriptBase.h, engine/CScriptThing.h, fable_string.h, stlport/fable_containers.h | 1: 0x00CEF950 |
| engine/CDefString.h, engine/CPersistContext_TransferableVector.h, stlport/fable_containers.h | 1: 0x00F334C0 |
| engine/NUISystem_CUIState.h, fable_string.h, stlport/fable_map.h | 1: 0x00429CFB |
| engine/CTCInventoryAbilities.h, rebuild_abi.h, stlport/fable_map.h | 1: 0x00450930 |
| engine/CDefString.h, engine/CTextureReplacementDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00470A28 |
| engine/CEnvironmentThemeDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00476F4F |
| engine/CCardDef.h, stlport/fable_containers.h | 1: 0x004EC01C |
| engine/CCardDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x004FA434 |
| engine/NUISystem_CComponent.h, stlport/fable_map.h | 1: 0x0057926B |
| engine/CEnginePrimitiveHandle.h, stlport/fable_containers.h, stlport/fable_map.h | 1: 0x005BAC98 |
| engine/CCharStringLessExpanded.h, fable_string.h, stlport/fable_map.h | 1: 0x005BAD36 |
| engine/CCountedPointer.h, engine/NUISystem_CManager.h | 1: 0x005BAC2E |
| rebuild_abi.h, stlport/fable_map.h | 1: 0x005BB066 |
| engine/CCountedPointer.h, engine/CThing.h, stlport/fable_containers.h | 1: 0x0065FD5E |
| engine/CCountedPointer.h, engine/CGameTimeManager.h, engine/CIsHornTaskWithThisHorn.h, engine/CTCVillage.h, engine/CThing.h, engine/CVillageDef.h, engine/CWorld.h, stlport/fable_algorithm.h | 1: 0x00660553 |
| engine/CCountedPointer.h, engine/CDefClassBase.h, engine/CDefString.h, engine/CIntelligentPointer.h, engine/CMainGameComponent.h, engine/CPlayer.h, engine/CPlayerManager.h, engine/CSubDefClassBase.h, engine/CTCBase.h, engine/CTCCreatureNavigation.h, engine/CTCPhysicsBase.h, engine/CTCThingOwner.h, engine/CTCVillage.h, engine/CTCVillageMember.h, engine/CThing.h, engine/CThingAICreature.h, engine/CThingBuilding.h, engine/CThingCompare_Nearest.h, engine/CThingFilter_HasTC.h, engine/CThingMarker.h, engine/CThingPlayerCreature.h, engine/CThingSearchTools.h, engine/CWorld.h, engine/HasGuardProperty.h, fable_string.h, stlport/fable_algorithm.h, stlport/fable_count_if.h | 1: 0x006605BB |
| engine/CIntelligentPointer.h, stlport/fable_containers.h | 1: 0x00660FC9 |
| engine/CTCShop.h, engine/CTCWeaponTrail.h, engine/ETCInterfaceType.h, fable_string.h | 1: 0x007770C0 |
| engine/CGroupMemberData.h, engine/CTCCreatureGroup.h, engine/CThingAICreature.h, engine/CWorld.h, engine/ThingAlive.h, fable_string.h, stlport/fable_containers.h | 1: 0x00812840 |
| engine/CHeroStatIncreaseData.h, fable_string.h, stlport/fable_map.h | 1: 0x0083B120 |
| engine/CScriptThing.h, fable_string.h, stlport/fable_containers.h | 1: 0x008AC5A0 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. Eleven differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `resize(n, const T&)`, `erase` with plain pointers, `push_back(const T&)`, constructors with an allocator argument, and `CVectorMap::LowerBound`, which returns STLport's plain pointer.

**Rows (79)**


**Own functions.** All 79 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x006BAA40, 0x009AC9E0 and 0x00669DF0 keep made-up names of their own; the kit changes only names that they call.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 79 tree, list, sound and def-class rows take their STLport and PDB names (C_R2PLAIN_5)`
- Body: `Heap, sort, tree, list and vector functions had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types. Members of the sound manager, of def classes and of the front end take the names of the PDBs. No shared header changes.`
