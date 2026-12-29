# C_NR408_1: names of the combined order: CCompositeSurfaceCache lists, CDecal, CCameraManagerDef and other rows by their PDB names, 26 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe, on the built objects:** `EXE C_NR408_1 rows 26 equal to Fable.exe 26 other bytes 0 other target 0`; `RETAIL rows 26 EQUAL 26` (exception tables, strings and unwind blocks too).
- **The pre-check ends with PRE6 STOP, and only at one place that main accepted beforehand:** step 6b lists the 2 unused copies outside the kit named below. All other steps are clean.
- **Four lines of EXPECTED_MOVES.tsv are written by hand, with main's yes** (logs/EXPECTED_ADD.tsv, logs/EXPECTED_DROP.tsv). The builder does not predict that 0x009D81E0 and 0x00B28E40 end as descriptive names, and it predicts that for 0x00AE4EA0, which stays a stand-in.
- **Open work: 0x00AE4EA0 does not have a finished name and must not be counted as one.** It had two names and has one now, the one that its caller 0x00AE6C70 uses. It stays a stand-in (`standin` in the tracker) until the class of 0x00AE6C70 gets its real name: C_NTEXT_2, best guess CParticleConstraintDebugLine.
- **2 unused copies outside the kit differ from their home: in 0x007F3E90 (`erase` of the vector of lightning branches) and in 0x007F2DC0 `CTCLightningNode::FrameUpdate`.** They stand there at HEAD already and are listed now because the home 0x004DBEE7, the deleting destructor of `CCountedPointer<CTCLightningNode::CLightningBranch>`, gets its own name. Nothing refers to them but debug data, the home comes first in link_order.txt, and each copy does the same as the home (89 runs in the emulator, 12 of 12 planted mistakes found; DIFFCOPY_OK.txt, logs/control). The kit changes neither row.
  - Tried in 0x007F3E90 (97 bytes): `ReleaseData` only declared gives a row of 54 bytes, the size pragma at the end of the file one of 52.
  - Tried in 0x007F2DC0 (1942 bytes): the size pragma at the end gives a row of 2453 bytes. With `ReleaseData` only declared the bytes stay, but the call at 0x007F30B6 goes to `ReleaseData` and not to the destructor 0x004DA6F7 as in Fable.exe, and the copy (30 bytes) is still not the home (28).

- **5 rows keep a test that only holds a copy of the function** (MODEL_TESTS.tsv): 0x004CAA00 0x00821A80 0x00A9D750 0x00AE8540 0x00AF5380. Such a test is no evidence for the row. In these rows nothing changes but one name: the object differs from HEAD's object only in the name of something it uses.
- **The other 21 rows have a test that links the object of the row**, 20 of them new. See Tests.
- **One global by its PDB name:** the bool at 0x013B8636, read in 0x004CAA00 and 0x00821A80, is `GResetThingUIDs` (Ego_r.pdb, FableWin.pdb and Ego_d.pdb). At HEAD the two rows call it by two made-up names, `g_bResetUIDsOnLoad` and `g_bResetThingUIDsOnMapLoad`.
- **Descriptive names** (no source has the original one, lines in descriptive_names.tsv):
  - `DisableVTuneCollection` 0x009D81E0. The landed caller 0x00402510 has used this name before; the row takes it over.
  - `GetDef<CEngineVideoOptionsDef>` 0x00B28E40. The PDBs hold this template for other classes; the class comes from its only caller 0x00B26360.
  - `CUnprovenRecord_00ae6c70` in 0x00AE4EA0, the name that its landed caller 0x00AE6C70 has for the element. Main accepted this pair. The best guess for the class is CParticleConstraintDebugLine: it fits the order of the names in FableWin.pdb and the size of 12 bytes, but two other classes of that size cannot be ruled out.
  - Four STLport functions whose exact name stands in no PDB: `_M_erase` 0x00450747, `erase` 0x004EA40B and `_M_clear` 0x004F963D are named after the container of their landed callers. **0x00B2EBB0 `~_List_base` needs reading, its evidence is weaker:** no caller and no stored address in Fable.exe, no PDB has this `_List_base` name, and its 25 bytes equal those of `~list` 0x00B2EC50, whose name FableWin.pdb has. It is named by its place: it stands below the destructor of the list, as in all 25 landed pairs of the two.
- **26 rows, not the 29 of the order.** Three more rows were left out because nothing in them changes: 0x00619D50 (white space), 0x00AC53F0 (white space and one unused class name) and 0x00AC5260, which only includes the file of 0x00AC53F0.
- **Left out before, 20 rows:**
  - 18 have nothing left to do (kits that landed since have corrected them): 0x0045655E 0x00453E80 0x00461F7C 0x0046244C 0x004D3DDB 0x004E0A4E 0x004E088A 0x005DB230 0x0062DC70 0x0084B570 0x008FEEF7 0x008FF152 0x008FFAAA 0x00900FD4 0x00905180 0x00A3E290 0x00B6C980 0x00F34C50.
  - 0x009054A0 only includes the file of 0x00905180, which does not change.
  - 0x00BCA4D0 would have changed white space only.
- **One new switch in a shared header, off by default:** `FABLE_RETAIL_CCAMERAMANAGERDEF_ASSIGN_DECL` in engine/CCameraManagerDef.h declares Copy and operator= for 0x0045D500; operator= has its own function 0x0045D505. Main accepted it.
- **The texts are the prepared ones of the combined order, with these changes:**
  - 0x0045D500, 0x00450747 and 0x008C5B70 stand on the shared headers engine/CCameraManagerDef.h, engine/CBlendedParticleEffectSet.h and engine/CCreatureAction_WaspQueenDie.h.
  - 0x008F5C50 stands on engine/NHeroStatModifierEvent_CHitThing.h, engine/CTCHeroStats.h, engine/CTCHeroExperience.h, engine/CCreatureStatsDef.h and engine/CThing.h. It has no class of its own any more.
  - 0x00B28E40 is the member template of engine/CDefinitionManager.h, without a cast and without a class of its own.
  - 0x004F963D is `_M_clear` of the shared `std::vector`, with the element of engine/CAttackHistoryCombo.h.
  - 0x004EA40B takes its element from engine/CEngineGraphic.h, 0x0098B390 its value from engine/C4DVector.h and 0x00BBCE10 its handle from engine/CEnginePrimitiveHandle.h.
  - 0x00ADB960 is written from the shared `std::vector<..>::reserve`.
  - 0x00B2EBB0 and 0x00B2EC50 include the file of 0x00B2EA90; all three functions come from one text.
  - 0x00BBCE10: `#pragma optimize("s", on)` stands at the end of the file. A member of a template takes the setting that holds there. So the list functions that the object also holds, `push_back` 0x0042B687, `insert` 0x0042AB33 and `_M_create_node` 0x00429FE3, have the bytes of Fable.exe.
  - 0x00BE26C0 stands on engine/CBaseClassNonCopyable.h.
  - 0x004DBEE7: the helper `DeleteOne_004dbee7` stands in an unnamed namespace, is never called, and only makes the compiler write the function. It is scaffolding, not retail; its Fidelity line says so.
- **Six rows keep classes of their own for which a shared header exists.** Each header was tried once in the row:

| Class | Row | Result of the try |
|---|---|---|
| CIndexedArray, CShaderRenderManager | 0x0098B390 | does not compile: the map of names is private in engine/CIndexedArray.h and has no function that reads it |
| CPhysicsMeshInfo with CMeshData | 0x00A25D20 | the class in the header does not declare BuildMesh |
| CCountedPointer, CIVCountedPointer | 0x00A25D20 | the templates of the headers have no `Sizeof`, which this function expands |
| CBankFileAsyncData, CPhysicsMesh, CResource, CResourceList, C3DMeshFileLoader | 0x00A25D20 | tried together with the two pointer templates, on which the row's members depend; did not compile |
| CVertexGroupBlockOptimiser | 0x00ADB960 | does not compile: the header has no CBlockInfo |
| C3DGroup2, C3DVertexBlend2, CArray | 0x00AE8540 | compiles, but `resize` gets 91 bytes and not 101 |
| CDecal, CParticleSystem, CArray, CRightHandedSet, CParticleEmitterList, CParticleEmitterManager | 0x00AF5380 | compiles, but the header has no constructor of CDecal that sets the members (29 bytes and not 64), so the function does not match |
| CEngineInternalPrimitiveParticleGroup | 0x00BBCE10 | compiles, but the function gets 149 bytes and not 154 |

  These headers need a new switch first. That is open work, not part of this change.

## 1. What changes

26 rows. 15 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR408_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00450747 | `void CLTextTreeWalkThrough::BuildTreeArray(TreeNode *)` | `void std::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet>>, std::less<long>>::_M_eras...` | descriptive: one-source:caller-binding |
| 0x0045D500 | `void CCameraManagerDef_Copy(CCameraManagerDef *, void *)` | `void CCameraManagerDef::Copy(CDefClassBase const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DBEE7 | `void * T::ScalarDeletingDestructor_004dbee7(unsigned int)` | `void * CCountedPointer<CTCLightningNode::CLightningBranch>::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x004EA40B | `std::CEngineGraphic * std::vector<std::CEngineGraphic>::erase(std::CEngineGraphic *, st...` | `CEngineGraphic * std::vector<CEngineGraphic>::erase(CEngineGraphic *, CEngineGraphic *)` | descriptive: one-source:caller-binding |
| 0x004F963D | `void std::vector<CAttackHistoryCombo>::_M_clear(void)` | `void std::vector<CAttackHistoryCombo>::_M_clear(void)` | descriptive: one-source:caller-binding |
| 0x008C5B70 | `@CCreatureAction_WaspQueenDie_HasFrameUpdate@4` | `bool CCreatureAction_WaspQueenDie::HasFrameUpdate(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F5C50 | `void CHitThing::ModifyHeroStats(CTCHeroStats *)` | `void NHeroStatModifierEvent::CHitThing::ModifyHeroStats(CTCHeroStats &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009D81E0 | `void ClearPendingFlag_009d81e0(void)` | `void DisableVTuneCollection(void)` | descriptive: style:caller-use |
| 0x00A25D20 | `void CPhysicsMeshData::BuildMesh(void)` | `void CPhysicsMeshInfo::CMeshData::BuildMesh(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AAFFF0 | `void * C3DAnimFileSequenceChunk::ScalarDeletingDestructor(unsigned int)` | `void * C3DAnimFileSequenceChunk::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AE4EA0 | `CUnprovenRecord12_00ae4ea0 * std::__uninitialized_copy<CUnprovenRecord12_00ae4ea0 *, CU...` | `CUnprovenRecord_00ae6c70 * std::__uninitialized_copy<CUnprovenRecord_00ae6c70 *, CUnprovenRecord_00ae6c70 *>(CUnprovenRecord_00ae6c70 *, CUnprovenRecord_00ae6c70 *, CU...` | descriptive: best-evidence:stlport-member-of-caller |
| 0x00AF7CA0 | `void CDecal_Delete(CDecal *)` | `void NParticleEngine::CDecal::Delete(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B28E40 | `bool CDefinitionManager::GetDef_00b28e40(CCharString const &, CDefPointer<CDefClassBase...` | `bool CDefinitionManager::GetDef<CEngineVideoOptionsDef>(CCharString const &, CDefPointer<CEngineVideoOptionsDef const> *) const` | descriptive: best-evidence:pdb-template-of-other-class |
| 0x00B2EBB0 | `std::list_T_00b2ebb0::~list_T_00b2ebb0(void)` | `std::_List_base<CCountedPointer<CCompositeSurfaceCache>>::~_List_base<CCountedPointer<CCompositeSurfaceCache>>(void)` | descriptive: best-evidence:place |
| 0x00B2EC50 | `std::list_T_00b2ec50::~list_T_00b2ec50(void)` | `std::list<CCountedPointer<CCompositeSurfaceCache>>::~list<CCountedPointer<CCompositeSurfaceCache>>(void)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0045D505 | `CCameraManagerDef & CCameraManagerDef::operator=(CCameraManagerDef const &)` | 0x0045D500 |
| 0x004D799A | `void CCountedPointer<CTCLightningNode::CLightningBranch>::ReleaseData(void)` | 0x004DBEE7 |
| 0x0084ACE0 | `void std::list<long>::remove(long const &)` | 0x00BBCE10 |
| 0x0098D820 | `void std::vector<C4DVector>::push_back(C4DVector const &)` | 0x0098B390 |
| 0x0098DB20 | `void CIndexedArray<CCharString>::push_back(CCharString const &)` | 0x0098B390 |
| 0x00A55420 | `C3DAnimFileSequenceChunk::~C3DAnimFileSequenceChunk(void)` | 0x00AAFFF0 |
| 0x00ADA7E0 | `CVertexGroupBlockOptimiser::CBlockInfo * std::__uninitialized_copy<CVertexGroupBlockOptimiser::CBlockInfo *, CVertexG...` | 0x00ADB960 |
| 0x00AE82C0 | `void std::vector<C3DGroup2>::_M_fill_insert(C3DGroup2 *, unsigned int, C3DGroup2 const &)` | 0x00AE8540 |
| 0x00AF7C10 | `NParticleEngine::CDecal::~CDecal(void)` | 0x00AF7CA0 |
| 0x00AF8AD0 | `void NParticleEngine::CDecal::operator delete(void *)` | 0x00AF7CA0 |
| 0x00B2EA90 | `void std::_List_base<CCountedPointer<CCompositeSurfaceCache>>::clear(void)` | 0x00B2EBB0, 0x00B2EC50 |
| 0x013B8636 | `bool GResetThingUIDs` | 0x004CAA00, 0x00821A80 |
| 0x013D2880 | `bool GEnableSIMD` | 0x00A9D750 |

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 26 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01292CFC | `CIntelligentPointer<const CThingBuilding>` | 1 | 1 | 1 | 1 | 0 | 0x00945D40 |
| 0x0129E8B8 | `C3DAnimFileSequenceChunk` | 11 | - | - | 11 | 0 | 0x00AAFFF0 |
| 0x0129F4FC | `NParticleEngine::CDecal` | 1 | 1 | 1 | 1 | 0 | 0x00AF5380 |
| 0x012A7D94 | `CLocalDetailObjectCollectionType` | 1 | 1 | 1 | 1 | 0 | 0x00BE26C0 |

**Renamed homes.** 15 homes change their name. 8 of the new names are in the PDBs. Not in this spelling in a PDB: 0x00450747 0x004EA40B 0x004F963D 0x009D81E0 0x00AE4EA0 0x00B28E40 0x00B2EBB0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x00450747 | `?BuildTreeArray@CLTextTreeWalkThrough@@QAEXPAVTreeNode@@@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@Z` |
| 0x0045D500 | `?CCameraManagerDef_Copy@@YIXPAVCCameraManagerDef@@PAX@Z` | `?Copy@CCameraManagerDef@@UAEXPBVCDefClassBase@@@Z` |
| 0x004DBEE7 | `?ScalarDeletingDestructor_004dbee7@T@@QAEPAXI@Z` | `??_G?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEPAXI@Z` |
| 0x004EA40B | `?erase@?$vector@UCEngineGraphic@std@@@std@@QAEPAUCEngineGraphic@2@PAU32@0@Z` | `?erase@?$vector@VCEngineGraphic@@V?$allocator@VCEngineGraphic@@@std@@@std@@QAEPAVCEngineGraphic@@PAV3@0@Z` |
| 0x004F963D | `?_M_clear@?$vector@VCAttackHistoryCombo@@@std@@QAEXXZ` | `?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ` |
| 0x008C5B70 | `@CCreatureAction_WaspQueenDie_HasFrameUpdate@4` | `?HasFrameUpdate@CCreatureAction_WaspQueenDie@@UBE_NXZ` |
| 0x008F5C50 | `?ModifyHeroStats@CHitThing@@QAEXPAVCTCHeroStats@@@Z` | `?ModifyHeroStats@CHitThing@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z` |
| 0x009D81E0 | `?ClearPendingFlag_009d81e0@@YAXXZ` | `?DisableVTuneCollection@@YIXXZ` |
| 0x00A25D20 | `?BuildMesh@CPhysicsMeshData@@QAEXXZ` | `?BuildMesh@CMeshData@CPhysicsMeshInfo@@QAEXXZ` |
| 0x00AAFFF0 | `?ScalarDeletingDestructor@C3DAnimFileSequenceChunk@@QAEPAXI@Z` | `??_GC3DAnimFileSequenceChunk@@UAEPAXI@Z` |
| 0x00AE4EA0 | `??$__uninitialized_copy@PAVCUnprovenRecord12_00ae4ea0@@PAV1@@std@@YIPAVCUnprovenRecord12_00ae4ea0@@PAV1@00ABU__false_type@0@@Z` | `??$__uninitialized_copy@PAVCUnprovenRecord_00ae6c70@@PAV1@@std@@YIPAVCUnprovenRecord_00ae6c70@@PAV1@00ABU__false_type@0@@Z` |
| 0x00AF7CA0 | `?CDecal_Delete@@YIXPAUCDecal@@@Z` | `?Delete@CDecal@NParticleEngine@@UAEXXZ` |
| 0x00B28E40 | `?GetDef_00b28e40@CDefinitionManager@@QAE_NABVCCharString@@AAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` | `??$GetDef@VCEngineVideoOptionsDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCEngineVideoOptionsDef@@@@@Z` |
| 0x00B2EBB0 | `??1list_T_00b2ebb0@std@@QAE@XZ` | `??1?$_List_base@V?$CCountedPointer@VCCompositeSurfaceCache@@@@V?$allocator@V?$CCountedPointer@VCCompositeSurfaceCache@@@@@std@@@std@@QAE@XZ` |
| 0x00B2EC50 | `??1list_T_00b2ec50@std@@QAE@XZ` | `??1?$list@V?$CCountedPointer@VCCompositeSurfaceCache@@@@V?$allocator@V?$CCountedPointer@VCCompositeSurfaceCache@@@@@std@@@std@@QAE@XZ` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00AAFFF0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00450747 | CLTextTreeWalkThrough TreeNode | none |
| 0x004DBEE7 | T | none |
| 0x004EA40B | CEngineGraphic | __false_type __type_traits random_access_iterator_tag vector |
| 0x004F963D | CAttackHistoryCombo SAttackHistoryEntry _STLP_alloc_proxy __false_type allocator vector | none |
| 0x008C5B70 | C | none |
| 0x008F5C50 | CCreatureStatsDef CHitThing CTCHeroExperience CTCHeroStats CThing pair | none |
| 0x00945D40 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0098B390 | C4DVector CC4DVectorArray CIndexedCharStringArray | CCharString CNameIndexMap CNameIndexNode CShaderRenderManager |
| 0x00A25D20 | CPhysicsMeshData | C3DMeshFileLoader CBankFileAsyncData CCPPointerInfo CCountedPointer CIVCountedPointer CPhysicsMesh CPhysicsMeshInfo CPhysicsMeshManager CResource CResourceList |
| 0x00AAFFF0 | C3DAnimFileSequenceChunk | none |
| 0x00ADB960 | _STLP_alloc_proxy _Vector_base __false_type allocator vector | CBlockInfo CVertexGroupBlockOptimiser |
| 0x00AE4EA0 | CUnprovenRecord12_00ae4ea0 | __false_type |
| 0x00B28E40 | CDefBase CDefPointer CDefVirtual CDefinitionManager CRefCounted | none |
| 0x00B2EA90 | _List_base _List_node _List_node_base _STLP_alloc_proxy allocator | none |
| 0x00B2EBB0 | list_T_00b2ebb0 | none |
| 0x00B2EC50 | list_T_00b2ec50 | none |
| 0x00BBCE10 | CEnginePrimitiveHandle CIdList SIdListNode | CEngineInternalPrimitiveParticleGroup CHandleList CIteratorArray CPrimitiveIterator SHandleListNode SListNodeBase |
| 0x00BE26C0 | CBaseClassNonCopyable | CLocalDetailObjectCollectionType SCollectionBlock_00be2680 |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCameraManagerDef.h | FABLE_RETAIL_CCAMERAMANAGERDEF_ASSIGN_DECL | engine/CCameraManagerDef.h: Copy and operator= 0x0045D505 are declared only | 0x0045D500 |

**Tests.** 20 tests are new and the one of 0x004F963D is respelled: these 21 declare the function only and link the object of the row; none of them links without it. Each was run again with one error at a time in the row or in the shared header it uses. All 101 errors were caught. The test of 0x00AE8540 holds a copy and is respelled; the other tests of MODEL_TESTS.tsv do not change.

**Comments.** Head comments that named a helper or a local class name the function of the PDB now. In 0x0098B390 the function 0x0098DB20 is called push_back (both PDBs), no longer Add.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 7, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00945D40, 0x00AF5380, 0x00BE26C0.
- Slot names against the homes: all 30 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z` (home 0x00485FF3) in 0x00821A80
  - `?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$p` (home 0x0042BEF2) in 0x0098B390

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x013D2880: 0x00AA0FA0, 0x00AA2110.
- The name of the element of 0x00AE4EA0 (see on top). 0x00AE6C70 belongs to another kit, so the name cannot change here.
- 5 tests hold a copy of the function (MODEL_TESTS.tsv).
- Step 4c counts 5 calls by a name that the called function does not have as its own; it is so at HEAD. 0x004CAA00 calls 0x004046B0 as `_List_base<CStringParserCommentBoundaries>::~_List_base` (own name: the destructor of the list, 3 calls), 0x00821A80 calls 0x0050EE40 as the constructor of CFileLargeThemePalette (own name: `CLayer::SetAllPolys`, 2 calls).
- The PDBs have `vector<CEngineGraphic>::erase` with the iterator classes of another STL. 0x004EA40B has the signature of STLport 4.6, which Fable.exe is built with.
- usedcopies.py on the built objects finds 2 unused copies in rows of the kit, in 0x00821A80 (home 0x00485FF3) and in 0x0098B390 (home 0x0042BEF2), USED 0. Both are there at HEAD.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 26.
- Behaviour tests (`logs/kit_tests.log`): 26 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 26 rows pass, 0 stop.
- Call targets (step 4c): C_NR408_1: 244 references, 0 BAD, 0 BAD VALUE, 5 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR408_1: 26 rows read, 27 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 26 row objects, 0 clashes; 20 new self names, 14 identical pick-any copies elsewhere, 2 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR408_1 renamed homes 20 call sites 22 groups to look at 0
- Local classes (`local_models.py`): 26 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 406 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the 2 unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.
- **Selection change (step 7d).** 6 homes, 0x00450747, 0x004DBEE7, 0x00AAFFF0, 0x00B28E40, 0x00B2EBB0, 0x00B2EC50, go from strong to pick-any: 2 deleting destructors, 4 template functions and members of class templates (0x00450747, 0x00B28E40, 0x00B2EBB0, 0x00B2EC50).
- Full gate, all steps, on this stage: GATES_PASS on 0eaef50d18 (`logs/land_check.log`).

## Landing

- Queue subject: land: 26 rows call and are called by their PDB names: the list of CCompositeSurfaceCache pointers, CDecal::Delete, CCameraManagerDef::Copy, CMeshData::BuildMesh and more, on shared headers and STLport templates (26 rows)
- Body: Work of the combined order (names and wrong copies). Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now, and callers use the name of the function that Fable.exe calls. The three functions of std::list<CCountedPointer<CCompositeSurfaceCache> > come from one text. NParticleEngine::CDecal::Delete 0x00AF7CA0, CPhysicsMeshInfo::CMeshData::BuildMesh 0x00A25D20 and CCreatureAction_WaspQueenDie::HasFrameUpdate 0x008C5B70 have their PDB names. No function changes its bytes.
