# NE3_NR6_B: class members, deleting destructors and one sort family of the NR6 list take their names

42 rows, 43 tracker moves: 1 split_unknown -> agree_descriptive, 3 standin -> agree_descriptive, 3 rtti_identified -> agree_pdb, 8 split_fixable -> agree_pdb, 10 split_unknown -> agree_pdb, 10 standin -> agree_pdb, 7 split_unknown -> agree_std, 1 standin -> agree_std (3 descriptive lines, 1 placement lines).

**Problem.** The rows were catalog guesses (`CGameEvent::AddUBYTE`, `CActiveFile::OnReadFinished`), stand-in destructors or models with an address in the name.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- Destructors and deleting destructors: the class comes from the vftable the row stores or stands in (RTTI), and the members from Ego_r.pdb.
- 0x00412020 ~CMemoryFile and 0x008EE900 ~Mass are pick-any copies of the class's inline destructor, as every other unit emits them; a scaffolding helper makes each file emit its copy.
- 0x00819A60, 0x0081A9E0, 0x0081BE80 and 0x0081D400 belong to one sort, 0x0081E0F0, and are instances of stlport/fable_containers.h. The landed 0x0081C5F0 and the sort give the element: pair<unsigned long, CSkeletalMorphs::CEntry>. HEAD read it as CSoundPair in 0x00819A60 and 0x0081A9E0.
- 0x00453327 and 0x0045334A are vector destructors; the constructors 0x00455876 (CSkyDef) and 0x00455C8A (CEngineLocalDetailGeneratorDef) emitted other copies of them. They get the two switches of the homes and the size pragma
 (retail's entries are unaligned, 0x00455876 and 0x00455C8A, as in every size-optimised unit), so the copies are identical.
- 0x00824E40 and 0x00A200B0 are descriptive: the tree type is proven for the first, the member or the tree by position. 0x00415E84 is a placement: a one-byte `ret` between two proven rows of main_game_component.obj with no gap.
- 0x004E26F1 calls ~vector 0x004DF907 by name.
- **A name changes owner.** HEAD binds `BeginInputLoading` at 0x00416268, which calls StreamInputsToFile and is BeginInputSaving; 0x0041627F calls StreamInputsFromFile and is BeginInputLoading. Both rows and their only caller 0x004189C2 are in this kit, so the name moves in one build (respell_batch's owner move, 6d9d5cb6dd).

**Edit.** **New header.** engine/CSkeletalMorphs.h holds the class CSkeletalMorphs as engine/CTCHeroMorph.h had it (Ego_r.pdb); that header includes it now. The four sort rows and the class text there share it.
0x00455899 and 0x00455CAB take the def vectors from stlport/fable_containers.h, and 0x00A23FF0 takes CPhysicsMeshInfo, CResource and the counted pointers from their shared headers; the nested CMeshData is a new opt-in of engine/CPhysicsMeshInfo.h.
Six shared headers get guarded opt-ins (declarations, or the out-of-line form of a function the class has); no layout change: engine/CMainGameComponent.h, CInputManager.h, CWaveLoader.h, CPhysicsMeshObject.h, CPhysicsMesh.h and
NGraphicAppearance_CTCGraphicAppearanceSprite.h. The size assertions keep their old line numbers (`FABLE_STATIC_ASSERT_AT`), so for all 2502 landed rows whose source or test reaches one of them the preprocessed text is the same as at HEAD (equiv_check.py: 0 differ).
**Copy booked as debt.** 0x00412020 and 0x004120C0 also emit the 5-byte `~CAFile` (`jmp ~CBaseClassNonCopyable`), as 53 landed units do. No landed row is the home of that name. The copy is unreferenced and identical to that of the landed 0x00401F30, so respell_batch books it with `--pk-debt` (PK_DEBT.tsv, T3_ADD.tsv lines at 0x0099A300, the address the table gives the name).

**Catalog names.** Eight rows whose catalog module was a stand-in (`_global`, `_gapscan`) take the class of their symbol there too (CATALOG_EDITS.tsv, with the manifest, oracle and label lines); without them the tracker would count the rows as catalog stand-ins.

**Descriptive lines.** 0x00A2B6F0 has its proven name now, so its old descriptive line is deleted.

**Tests.** Unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00412020 | proven | `??1CMemoryFile@@UAE@XZ` | stores the vftable 0x0122E0FC (RTTI .?AVCMemoryFile@@), calls CMemoryFile::Close 0x009E9390, destroys Pathname (+0x20) with |
| 0x00412070 | proven | `?GetPathname@CMemoryFile@@UBE?AVCWideString@@XZ` | slot 11 of the RTTI class table 0x0122E0FC (CMemoryFile), in no other table; Ego_r.pdb and FableWin.pdb list the function. Pathname +0x20 is an Ego_r.pdb member. |
| 0x004120C0 | proven | `??_GCMemoryFile@@UAEPAXI@Z` | slot 0 of the class table 0x0122E0FC; the class is that of the destructor 0x00412020 (RTTI .?AVCMemoryFile@@). Compiler-generated: the copy of that unit. |
| 0x00415E84 | placed | `?ValidateDefinitions@CMainGameComponent@@IAEXXZ` | by place: both PDBs; Ego_r has OnPreDeviceReset, ValidateDefinitions (1 byte) and GFLogMemoryUse back to back, and retail has 0x00415E83, this byte and 0x00415E85 with no gap. |
| 0x00416268 | proven | `?BeginInputSaving@CMainGameComponent@@IAEXABVCWideString@@@Z` | calls CInputManager::StreamInputsToFile 0x009F4CF0; Ego_r.pdb has BeginInputSaving and BeginInputLoading back to back in this order, 23 bytes each, |
| 0x0041627F | proven | `?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z` | calls CInputManager::StreamInputsFromFile 0x009F5E10; stands directly after BeginInputSaving in Ego_r.pdb and in retail, 23 bytes each. |
| 0x004189C2 | caller | `?Run@CMainGameComponent@@UAE_NPAPAVCGameComponent@@@Z` | calls 0x00416268 and 0x0041627F by name |
| 0x00418C3B | caller | `?GenerateMetFilesFromLugFiles@CMainGameComponent@@SIXXZ` | calls 0x00412020 by name |
| 0x00453327 | proven | `??1?$vector@VCLensFlareElementDef@@V?$allocator@VCLensFlareElementDef@@@std@@@std@@QAE@XZ` | its only caller, the deleting destructor of CSkyDef 0x00455899 (vftable 0x0123353C), destroys the member FlareElements at +0x74 (Ego_r.pdb) with it. |
| 0x0045334A | proven | `??1?$vector@VCEngineLocalDetailLayerDef@@V?$allocator@VCEngineLocalDetailLayerDef@@@std@@@std@@QAE@XZ` | its only caller, the deleting destructor of CEngineLocalDetailGeneratorDef 0x00455CAB (vftable 0x01233674), destroys the member Layers at +0x3C (Ego_r.pdb) with it. |
| 0x00455876 | caller | `??0CSkyDef@@QAE@XZ` | its copy of the member vector's destructor is the home's 0x00453327 |
| 0x00455899 | caller | `?CSkyDef_scalar_deleting_destructor@@YIPAXPAVCSkyDef@@HI@Z` | calls 0x00453327 by name |
| 0x00455C8A | caller | `??0CEngineLocalDetailGeneratorDef@@QAE@XZ` | its copy of the member vector's destructor is the home's 0x0045334A |
| 0x00455CAB | caller | `?CEngineLocalDetailGeneratorDef_scalar_deleting_destructor@@YIPAXPAVCEngineLocalDetailGeneratorDef@@HI@Z` | calls 0x0045334A by name |
| 0x004DF907 | proven | `??1?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAE@XZ` | called twice by ~CShopDef 0x004E26F1 for the members DefaultStock and StockCategoryDefaults (Ego_r.pdb). |
| 0x004E1B08 | proven | `??1?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@XZ` | called by ~CTCTrapBase 0x007891F8 (HitThings) and ~CTCDExplosion 0x004E3EE1 (Emitters), both of this type in Ego_r.pdb. Its call 0x004DBE73 binds the name of account B's kit B_SH_RANGEHOMES_1, so that address has one name again. |
| 0x004E26F1 | caller | `??1CDefPointeeBase_Derived_004e26f1@@UAE@XZ` | calls 0x004DF907 by name |
| 0x004E3EE1 | caller | `??1CTCDExplosion@@QAE@XZ` | calls 0x004E1B08 by name |
| 0x004E40A0 | proven | `??1?$vector@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@V?$allocator@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@@std@@@std@@QAE@XZ` | its only caller ~CTCLightningNode 0x004E769F destroys the member LightningBranches (Ego_r.pdb) with it. |
| 0x004E769F | caller | `??1CTCLightningNode@@UAE@XZ` | calls 0x004E40A0 by name |
| 0x00655164 | proven | `??_G?$CIntelligentPointer@$$CBVCThingPhysical@@@@UAEPAXI@Z` | slot 0 of the vftable 0x0125A294, whose RTTI type descriptor is .?AV?$CIntelligentPointer@$$CBVCThingPhysical@@@@. |
| 0x0065E17C | proven | `??_G?$CIntelligentPointer@VCThingTrackNode@@@@UAEPAXI@Z` | slot 0 of the vftable 0x0125A89C, whose RTTI type descriptor is .?AV?$CIntelligentPointer@VCThingTrackNode@@@@. |
| 0x0077C7D0 | proven | `?IsAppearanceSentEveryRenderFrame@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAE_NXZ` | slot 4 of the component vftable 0x0126AE78 (RTTI, base at +0x0C); both PDBs. |
| 0x007891F8 | caller | `??1CTCTrapBase@@UAE@XZ` | calls 0x004E1B08 by name |
| 0x00819A60 | proven | `??$__unguarded_linear_insert@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@U10@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z` | every caller that names its element sorts pair<unsigned long, CSkeletalMorphs::CEntry>: __insertion_sort 0x0081C5F0 (landed, reached from |
| 0x0081A9E0 | proven | `??$__unguarded_insertion_sort_aux@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@00V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z` | called only by __final_insertion_sort 0x0081D400 of the sort over pair<unsigned long, CSkeletalMorphs::CEntry> 0x0081E0F0. |
| 0x0081BE80 | proven | `??$__linear_insert@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0U10@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z` | it calls __unguarded_linear_insert 0x00819A60 and __copy_backward 0x00819720 of the sort over pair<unsigned long, CSkeletalMorphs::CEntry> |
| 0x0081D400 | proven | `??$__final_insertion_sort@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z` | sort<pair<unsigned long, CSkeletalMorphs::CEntry>*, CKeyPairCompareLess<..>> 0x0081E0F0 binds this address with it. |
| 0x00824E40 | descriptive | `?clear@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@QAEXXZ` | the clear body of the tree whose _M_erase is 0x00824830 (CScriptedMapBrush's ThingsToDelete / ThingsToAdd, |
| 0x008EE900 | proven | `??1Mass@@UAE@XZ` | it stores the class vftable 0x01288230 (RTTI .?AVMass@@) and returns; ??_GMass 0x008EE910 follows it; both PDBs. |
| 0x008FEB05 | proven | `??_G?$CIntelligentPointer@VCVillageTaskCrowd@@@@UAEPAXI@Z` | slot 0 of the vftable 0x0128B0B8, whose RTTI type descriptor is .?AV?$CIntelligentPointer@VCVillageTaskCrowd@@@@. |
| 0x00A11810 | proven | `?GetAllDummyObjectNames@CPhysicsMeshObject@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z` | both PDBs; the sibling GetNoDummyObjects 0x00A11800 has the same shape. Callee: CPhysicsMesh::GetAllDummyObjectNames 0x00A6D090. |
| 0x00A200B0 | descriptive | `?_M_leftmost@?$_Rb_tree@JU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Select1st@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@IBEAAPAU?$_Rb_tree_node@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@XZ` | the middle of the run 0x00A200A0 (+4), 0x00A200B0 (+8), 0x00A200C0 (+0xC) = STLport 4.6 _M_root, _M_leftmost, |
| 0x00A23FF0 | proven | `?IsResourceLoaded@CMeshData@CPhysicsMeshInfo@@UBE_NXZ` | slot 4 of the RTTI class table 0x0129CD78 (CPhysicsMeshInfo::CMeshData), in no other table; Ego_r.pdb and FableWin.pdb list the function. |
| 0x00A2B610 | proven | `??_GCMeshData@CPhysicsMeshInfo@@UAEPAXI@Z` | slot 0 of the RTTI class table 0x0129CD78 (CPhysicsMeshInfo::CMeshData); calls ~CMeshData 0x00A2B630. Compiler-generated: the copy of the |
| 0x00A2B6D0 | proven | `??_GCMeshData@C3DMeshInfo@@UAEPAXI@Z` | slot 0 of the RTTI class table 0x0129CDD0 (C3DMeshInfo::CMeshData); calls ~CMeshData 0x00A2B6F0. Compiler-generated: the copy of the unit of 0x00A2B6F0. |
| 0x00A2B6F0 | proven | `??1CMeshData@C3DMeshInfo@@UAE@XZ` | the deleting destructor 0x00A2B6D0 in slot 0 of the RTTI class table 0x0129CDD0 (C3DMeshInfo::CMeshData) calls it; compiler-generated (Ego_r.pdb members LODMeshes +0x08, MeshStats +0x18). |
| 0x00A6D090 | proven | `?GetAllDummyObjectNames@CPhysicsMesh@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z` | Ego_r.pdb `?GetAllDummyObjectNames@CPhysicsMesh@@QBEXAAV?$vector@VCCharString@@...@Z`; |
| 0x00AAD110 | proven | `??0CWaveLoader@@QAE@XZ` | called on the stack object that CWaveLoader::LoadWaveFile 0x00AAD650 runs on (0x00A4288C); Ego_r.pdb lists it. |
| 0x00B2AA50 | proven | `??1CEngineCamera@@UAE@XZ` | called only by the scalar deleting destructor 0x00B31C70 of the RTTI table 0x012A12A4 (CEngineCamera); ends in ~CEngineComponent 0x00B59730. Compiler-generated: the copy of the unit of 0x00B31700. |
| 0x00B31700 | caller | `??0CEngineCamera@@QAE@_N@Z` | its class table 0x012A12A4 takes the landed CEngineComponent and CEngineCamera method names instead of `v00` and `v01` |
| 0x00B31C70 | proven | `??_GCEngineCamera@@UAEPAXI@Z` | slot 0 of the RTTI class table 0x012A12A4 (CEngineCamera); calls ~CEngineCamera 0x00B2AA50. Compiler-generated: the copy of the unit of 0x00B31700. |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 42 rows, none new. Two reached copies changed, both to retail's form. `??_GCSkyDef@@UAEPAXI@Z` in 0x00455876 (slot 0 of the class table 0x0123353C) is now 38 bytes and byte for byte the retail function 0x00455899 (it was 40 bytes); its landed row keeps its stand-in name. `??_GCEngineLocalDetailGeneratorDef@@UAEPAXI@Z` in 0x00455C8A (slot 0 of the class table 0x01233674) now calls the member vector destructor out of line and is 38 bytes like retail; it grades EQ at 0x00455CAB, whose landed row keeps its stand-in name, so NOHOME_BOOK.tsv books that address.

**Definers.** The 31 new selves were compared with every landed object that defines one of them (gate step 6b's reading). 31 copies are identical. Three units outside the kit (0x004FE2A0, 0x009E97B0, 0x0065B854) hold a differing copy, reached through the class table they store, that is in HEAD already. Each is booked in T3_ADD.tsv, and each home links first (DIFFCOPY_OK.txt).

**Names still open at the link.** No row. 0x004DFC27 and 0x004DBE73 took their STLport names with account B's landed kit B_SH_RANGEHOMES_1; 0x004E40A0 and 0x004E1B08 were their last callers under another name, so both addresses settle with this kit.

**Rows of NE3_SELF_1 (landed).** 0x00A6D090 was the last wrong caller of 0x00A72F40, which agrees after this kit. 0x00824E40 now names 0x00824830; one wrong caller of that is left, 0x00825830, for a later kit.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: class members, deleting destructors and one sort family of the NR6 list take their names, 43 tracker moves (kit NE3_NR6_B)`
- Body: `CMemoryFile, Mass, CEngineCamera, CMainGameComponent, CInputManager, two def vectors and the insertion sort over pair<unsigned long, CSkeletalMorphs::CEntry>.`
