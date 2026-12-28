# C_FILLINSERT_1: the vector's fill insert is public, 30 rows

Account C link-first kit, from the shared addresses that had more than one name. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **The access is STLport's, not a PDB's**: no PDB can have the name (see the paragraph on stlport/fable_containers.h below).
- **Six rows that are not among the 30 change the name they call** without a change in their code: 0x0067F220, 0x007B00C0, 0x007B9EC0, 0x00A90D60, 0x00B1A870, 0x00B22670. Their own bytes are the same with the new header; only the letter of the name changes. The homes take the public name in this kit, the binding lines of `_M_fill_insert` change with them (ORACLE_EDITS.tsv), and the six objects find the homes by that name as soon as the header has landed.
- **/Gr is new for 0x00BCD660 and 0x00BCDEE0; 0x00B94540 loses /d2inlT150.**
- **The names that four of these callers use now, 0x0067F220, 0x007B00C0, 0x007B9EC0 and 0x00A90D60, were read off their objects**, compiled with the headers of the kit. A first run of that check (twoname.py) had no object for the first three: the script started the compiler without the path of the tree. It stopped there and let nothing pass. The run that counts is the second one, with every outside caller compiled.
- **Unwind rows of renamed parents: 0.** None of the renamed functions of the kit has one.
- **Four copies that nothing uses are booked in PK_DEBT.tsv**: the copy constructor and the assignment of `CArray<C3DVector>` (homes 0x006F0810 and 0x0075B8D0) in 0x00BCD660 and in 0x00BCDEE0, equal to the copies in the landed 0x00B122C0.
- **Seven copies that a row of the kit uses still differ from Fable.exe, all seven as at HEAD, with the same size; none is new**: in 0x007AFE20 the one of 0x004D6931 (30 bytes), in 0x007B9B40 the one of 0x0065D7BA (30), in 0x00A91640 those of 0x00A96A90 (81), 0x0066E370, 0x00A97CE0 and 0x00A97AB0 (318 each), in 0x00B94540 the one of 0x00B93E40 (27).
- **0x00A91640 loses its own form of `vector<C3DVector>::resize`.** The row wrote the function out itself, with 98 bytes for 87 in Fable.exe, and used that copy. The text stands in engine/C3DVector.h now, under a switch. comdat_cmp.py says IDENTICAL for both copies in the row's object: `resize` against its home 0x0075C040 and `_M_fill_insert` against its home 0x0075BB00.

## 1. What changes

108 rows are in the kit, and 40 of them have a changed source file. 30 of the 40 are the work of this kit. The other ten, 0x0067DF60, 0x0067E4E0, 0x0067E5F0, 0x0067E720, 0x0067E870, 0x0067EA30, 0x0067EC70, 0x0067F220, 0x0067F3A0 and 0x0067F430, get one comment line from the kit builder, `// Flags: /O2 /Oy /W3 /Gr`, which says what their catalog flags are at HEAD. The same line goes into 0x0067EF00, 0x00B96280 and 0x00BCDEE0, and a `// Leaf:` line into 0x00BCD660. The files of the other 68 rows stay as they are. 62 of them are homes of functions of which an object of the 40 holds a copy (OWNERS.tsv), five are callers whose binding line takes the new name (TABLE_CHANGES.tsv: 0x007B00C0, 0x007B9EC0, 0x00A90D60, 0x00B1A870, 0x00B22670); the checks read them along.

0x005790FC (std::uninitialized_fill_n for ExperienceSpendInfo) comes along with its text as it is: C_SHARED_1B gave it the switch FABLE_RETAIL_CHUNK_READER_PASS29, under which stlport/fable_containers.h makes _M_fill_insert protected, and this kit takes those lines out; the row does not use the function and its object is the same. The comment at the switch FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 in stlport/fable_containers.h, which now also names 0x004F9DF8 (CCardPositionsDef), belongs to C_CARDPOS_1; no line of code changes there.

13 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_FILLINSERT_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00442770 | `void std::vector<unsigned int>::resize(unsigned int, unsigned int const &)` | `void std::vector<float>::resize(unsigned int, float const &)` | descriptive: one-source:caller-binding |
| 0x0067EF00 | `void std::vector<CDegradableInfo>::_M_fill_insert(CDegradableInfo *, unsigned int, CDeg...` | `void std::vector<CDegradableInfo>::_M_fill_insert(CDegradableInfo *, unsigned int, CDegradableInfo const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x0075BB00 | `void std::vector<C3DVector>::_M_fill_insert(C3DVector *, unsigned int, C3DVector const &)` | `void std::vector<C3DVector>::_M_fill_insert(C3DVector *, unsigned int, C3DVector const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x007AFE20 | `void std::vector<CIntelligentPointer<CThingAICreature>>::_M_fill_insert(CIntelligentPoi...` | `void std::vector<CIntelligentPointer<CThingAICreature>>::_M_fill_insert(CIntelligentPointer<CThingAICreature> *, unsigned int, CIntelligentPointer<CThingAICreature> co...` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x007B9B40 | `void std::vector<CIntelligentPointer<CThingObject>>::_M_fill_insert(CIntelligentPointer...` | `void std::vector<CIntelligentPointer<CThingObject>>::_M_fill_insert(CIntelligentPointer<CThingObject> *, unsigned int, CIntelligentPointer<CThingObject> const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x009D3A20 | `void std::vector<CBankFile::CRuntimeData>::_M_fill_insert(CBankFile::CRuntimeData *, un...` | `void std::vector<CBankFile::CRuntimeData>::_M_fill_insert(CBankFile::CRuntimeData *, unsigned int, CBankFile::CRuntimeData const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x00A97F70 | `void std::vector<CCountedPointer<C3DGroup2>>::_M_fill_insert(CCountedPointer<C3DGroup2>...` | `void std::vector<CCountedPointer<C3DGroup2>>::_M_fill_insert(CCountedPointer<C3DGroup2> *, unsigned int, CCountedPointer<C3DGroup2> const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |
| 0x00B95F60 | `Elem * Uninit_copy(Elem *, Elem *, Elem *, Tag)` | `CCountedPointer<CEngineSceneGrid> * std::__uninitialized_copy<CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid> *>(CCountedPointer<CEngineSceneGri...` | descriptive: one-source:caller-binding |
| 0x00B96760 | `void std::fill<CCountedPointer<CUnprovenPointee_00b97cb0> *, CCountedPointer<CUnprovenP...` | `void std::fill<CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid>>(CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid> *, CCount...` | FableWin.pdb, Ego_d.pdb |
| 0x00B97CB0 | `void std::vector<CCountedPointer<CUnprovenPointee_00b97cb0>>::_M_insert_overflow(CCount...` | `void std::vector<CCountedPointer<CEngineSceneGrid>>::_M_insert_overflow(CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid> const &, std::__false_ty...` | descriptive: one-source:caller-binding |
| 0x00B97E90 | `void std::vector<CCountedPointer<CUnprovenPointee_00b97cb0>>::_M_fill_insert(CCountedPo...` | `void std::vector<CCountedPointer<CEngineSceneGrid>>::_M_fill_insert(CCountedPointer<CEngineSceneGrid> *, unsigned int, CCountedPointer<CEngineSceneGrid> const &)` | descriptive: one-source:caller-binding |
| 0x00F28100 | `void CRetailVector_elem60::resize(unsigned long, SElement60 const &)` | `void std::vector<CArenaWaveDef>::resize(unsigned int, CArenaWaveDef const &)` | descriptive: one-source:caller-binding |
| 0x00F281E0 | `void std::vector<CArenaWaveDef>::_M_fill_insert(CArenaWaveDef *, unsigned int, CArenaWa...` | `void std::vector<CArenaWaveDef>::_M_fill_insert(CArenaWaveDef *, unsigned int, CArenaWaveDef const &)` | STLport 4.6, stl/_vector.h line 370 (public); only the access changes |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00441020 | `void std::vector<float>::_M_fill_insert(float *, unsigned int, float const &)` | 0x00442770 |
| 0x0075C040 | `void std::vector<C3DVector>::resize(unsigned int, C3DVector const &)` | 0x00BCD660 |
| 0x007B4E00 | `void std::vector<CCrimeWaitingForBribe>::_M_fill_insert(CCrimeWaitingForBribe *, unsigned int, CCrimeWaitingForBribe ...` | 0x007B5210 |
| 0x0081CE50 | `void std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry>>::_M_fill_insert(std::pair<unsigned long, CSkeleta...` | 0x0081D9F0 |
| 0x00B83B00 | `void std::vector<CCountedPointer<CParticleSimulation>>::_M_fill_insert(CCountedPointer<CParticleSimulation> *, unsign...` | 0x00B83FC0 |
| 0x00B8FD40 | `void CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults(float)` | 0x00BCD660 |
| 0x00B95FA0 | `CCountedPointer<CEngineSceneGrid> * std::__uninitialized_fill_n<CCountedPointer<CEngineSceneGrid> *, unsigned int, CC...` | 0x00B97CB0 |
| 0x00B96150 | `CCountedPointer<CEngineSceneGrid> * std::uninitialized_fill_n<CCountedPointer<CEngineSceneGrid> *, unsigned int, CCou...` | 0x00B97E90 |
| 0x00B96280 | `CCountedPointer<CEngineSceneGrid> * std::__copy_backward<CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngine...` | 0x00B97E90 |
| 0x00B96920 | `void std::__destroy_aux<CCountedPointer<CEngineSceneGrid> *>(CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEn...` | 0x00B97CB0 |
| 0x00BCDE70 | `void std::vector<CArray<C3DVector>>::resize(unsigned int, CArray<C3DVector> const &)` | 0x00BCD660 |
| 0x00F28170 | `CArenaWaveDef * std::vector<CArenaWaveDef>::erase(CArenaWaveDef *, CArenaWaveDef *)` | 0x00F28100 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00BCD660 - -> /O2 /Oy /W3 /Gr, 0x00BCDEE0 - -> /O2 /Oy /W3 /Gr, 0x00B94540 /O2 /Oy /W3 /d2inlT150 -> /O2 /Oy /W3.

**Not a plain rename.** `std::vector<T>::_M_fill_insert` had two spellings. Most homes have the public one, seven had the protected one, because three switches of stlport/fable_containers.h put `protected:` in front of the member. No PDB has the name, not once: Ego_r.pdb, FableWin.pdb and Ego_d.pdb come from builds with Visual C++'s own library, whose `_Insert_n` is protected (IAEX, 1086, 2106 and 1947 names). Some comments took that letter for the access of `_M_fill_insert`; they are gone. At HEAD 124 homes are QAE and 7 IAE; after this kit no name of `_M_fill_insert` is IAE. STLport 4.6 itself has the member public, at line 370 of stl/_vector.h; the `protected:` part of the class ends before it. So a row under one switch and a row without it could not call the same function by one name. 0x00BCD660 (CEngineInternalPrimitiveWeaponTrail::Update) and 0x00BCDEE0 (the resize of its two tracks) wrote their classes out by hand. Eight homes that these rows and their neighbours call had made-up or wrong names: six of the vector of `CCountedPointer<CEngineSceneGrid>` (an element called CUnprovenPointee_00b97cb0, or a struct Elem), 0x00F28100 (CRetailVector_elem60) and 0x00442770 (`unsigned int` for float). The kit has 108 rows.

**Renamed homes.** 13 homes change their name. 1 of the new names are in the PDBs. Not in this spelling in a PDB: 0x00442770 0x0067EF00 0x0075BB00 0x007AFE20 0x007B9B40 0x009D3A20 0x00A97F70 0x00B95F60 0x00B97CB0 0x00B97E90 0x00F28100 0x00F281E0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x0067EF00 | `?_M_fill_insert@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@IAEXPAVCDegradableInfo@@IABV3@@Z` | `?_M_fill_insert@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@QAEXPAVCDegradableInfo@@IABV3@@Z` |
| 0x0075BB00 | `?_M_fill_insert@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@IABV3@@Z` | `?_M_fill_insert@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXPAVC3DVector@@IABV3@@Z` |
| 0x007AFE20 | `?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingAICreature@@@@IABV3@@Z` | `?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXPAV?$CIntelligentPointer@VCThingAICreature@@@@IABV3@@Z` |
| 0x007B9B40 | `?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingObject@@@@IABV3@@Z` | `?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXPAV?$CIntelligentPointer@VCThingObject@@@@IABV3@@Z` |
| 0x009D3A20 | `?_M_fill_insert@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@IAEXPAVCRuntimeData@CBankFile@@IABV34@@Z` | `?_M_fill_insert@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@QAEXPAVCRuntimeData@CBankFile@@IABV34@@Z` |
| 0x00A97F70 | `?_M_fill_insert@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DGroup2@@@@IABV3@@Z` | `?_M_fill_insert@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@QAEXPAV?$CCountedPointer@VC3DGroup2@@@@IABV3@@Z` |
| 0x00F281E0 | `?_M_fill_insert@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@IAEXPAVCArenaWaveDef@@IABV3@@Z` | `?_M_fill_insert@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXPAVCArenaWaveDef@@IABV3@@Z` |
| 0x00442770 | `?resize@?$vector@IV?$allocator@I@std@@@std@@QAEXIABI@Z` | `?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z` |
| 0x00B95F60 | `?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z` | `??$__uninitialized_copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABU__false_type@0@@Z` |
| 0x00B96760 | `??$fill@PAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@V1@@std@@YIXPAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@0ABV1@@Z` | `??$fill@PAV?$CCountedPointer@VCEngineSceneGrid@@@@V1@@std@@YIXPAV?$CCountedPointer@VCEngineSceneGrid@@@@0ABV1@@Z` |
| 0x00B97CB0 | `?_M_insert_overflow@?$vector@V?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@V?$allocator@V?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@ABV3@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z` |
| 0x00B97E90 | `?_M_fill_insert@?$vector@V?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@V?$allocator@V?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@@std@@@std@@QAEXPAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@IABV3@@Z` | `?_M_fill_insert@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@IABV3@@Z` |
| 0x00F28100 | `?resize@CRetailVector_elem60@@QAEXKABUSElement60@@@Z` | `?resize@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXIABVCArenaWaveDef@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00442770 | allocator vector | none |
| 0x0075C040 | _STLP_alloc_proxy allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag pair random_access_iterator_tag vector | none |
| 0x007B5210 | CCrimeWaitingForBribe allocator vector | none |
| 0x0081D9F0 | CDefString CEntry CSkeletalMorphs _STLP_alloc_proxy allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag pair random_access_iterator_tag vector | none |
| 0x009D4010 | CBankFile CRuntimeData __false_type allocator random_access_iterator_tag vector | none |
| 0x00B21E90 | CCharString CPSCSplineBase CPersistContext CSplineRandomOffsetData | none |
| 0x00B22100 | CDataInputStream CPSCSplineBase CSplineRandomOffsetData | none |
| 0x00B83FC0 | CDefPointer _STLP_alloc_proxy __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag random_access_iterator_tag vector | none |
| 0x00B95F60 | Elem Tag | none |
| 0x00B96150 | __false_type | none |
| 0x00B96280 | random_access_iterator_tag | none |
| 0x00B97CB0 | _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x00B97E90 | _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag random_access_iterator_tag vector | none |
| 0x00B98170 | CDefPointer _STLP_alloc_proxy __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag random_access_iterator_tag vector | none |
| 0x00BCD660 | CEngineInternalPrimitiveWeaponTrail CEnginePrimitive CEnginePrimitiveWeaponTrailUpdateView CNativeVector12 CWeaponTrailEntry CWeaponTrailListHead CWeaponTrailListNode | none |
| 0x00BCDEE0 | CArray _STLP_alloc_proxy _Vector_base allocator pair vector | none |
| 0x00F28100 | CRetailVector_elem60 SElement60 | none |

**New headers** (one class each):

- engine/CEngineInternalPrimitiveWeaponTrail.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DVector.h | FABLE_RETAIL_C3DVECTOR_VECTOR_RESIZE_OUTOFLINE | engine/C3DVector.h: vector<C3DVector>::resize(n, x) as a call, with STLport's erase expanded in it, so that a copy of it equals its home 0x0075C040 | 0x00A91640 |

**0x00A91640 and 0x00B21E90 used wrong copies.** C3DPrimitive2::InitialiseFromMeshFileData and CSplineRandomOffsetData::DatabaseSerialise each brought a copy of `vector<C3DVector>::resize` (98 and 125 bytes, home 87) and one of `_M_fill_insert` (308 and 460 bytes, home 311), and used them. That is so at HEAD too; with one name for `_M_fill_insert` it can be seen. 0x00B21E90 takes the switch FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: `resize` is only declared, both copies are gone and the call goes to the home. In 0x00A91640 a declaration alone changes the function itself, so the row keeps both copies, now equal to their homes. The same file brought used wrong copies of `vector<C3DVertex2>::_M_fill_insert` (311 bytes, home 0x00A97040 has 307) and `_M_insert_overflow` (261 bytes, home 0x00A96B30 has 233), at HEAD as well. The row only declares `_M_fill_insert` for that type now, beside its other declaration of this kind, and both copies are gone. The code of both functions is the same as at HEAD.

**engine/C3DVector.h** gets one switch, for 0x00A91640 only. It holds STLport's `resize`, with `erase(first, last)` as a forced inline specialisation and `__copy` declared as a call, all for C3DVector alone: the vectors of other types in that file keep their inline `resize`. What was tried before it, on the text of the kit; Fable.exe has 4344 bytes for the function, 87 for `resize` 0x0075C040 with `erase` expanded in it and `__copy` called:

| Form | The function | Copy of `resize` | Copy of `erase` |
|---|---|---|---|
| the shared vector as it is, /d2inlT106 (the row's flag at HEAD), and the same with T107, T108, T109, T110 | 4519 | 98 | 106 |
| the same with /Gr as well | 4519 | 98 | 106 |
| the same without a flag | 4282 | 104 | 57 |
| FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY | 4282 | none | none |
| FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE | 4296 | 98 | 106 |
| FABLE_RETAIL_STLP_COPY_NOINLINE | 4476 | 104 | 57 |
| the last two together | 4296 | 104 | 57 |
| `resize` only declared, for C3DVector alone | 4330 | none | none |
| `resize` not expanded, for C3DVector alone, `erase` left to the compiler (the text at HEAD) | 4344 | 98 | 106 |
| the same and `__copy` a call | 4344 | 104 | 57 |
| the new switch: the same and `erase` expanded | 4344 | 87 | 38, unused |

The row has an Inline-budget line for it.

**The header stlport/fable_containers.h.** The declaration of `_M_fill_insert` stands once, public, without the `#if` over FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE, FABLE_RETAIL_GROUP_REMAP_PASS29 and FABLE_RETAIL_CHUNK_READER_PASS29. The switches do the rest of their work as before. No other line changes.

**What the header changes in other rows.** All 36,400 landed rows whose files reach a changed header were preprocessed with the headers of HEAD and with the new ones. The source text changes in 75 of them; these 75 were compiled with both and compared section by section. 58 objects are the same. In 17 the only difference is the letter in the name of `_M_fill_insert`; no byte and no other name changes. Eleven of the 17 are rows of this kit. The six others, none of them among the 30, are 0x0067F220, 0x007B00C0, 0x007B9EC0, 0x00A90D60, 0x00B1A870 and 0x00B22670; their texts do not change, their objects call the public name through the header, and the binding tables follow. The text of 29 landed tests outside the kit changes in the same way; all 29 were built and run with the new headers, and pass.

**The seven homes**, IAE to QAE: 0x0067EF00, 0x0075BB00, 0x007AFE20, 0x007B9B40, 0x009D3A20, 0x00A97F70, 0x00F281E0. Their bytes stay. The two of them that have a line in descriptive_names.tsv (0x009D3A20, 0x00A97F70) keep it with the new spelling, without the sentence that called the member protected after the PDBs.

**Three hand lines in EXPECTED_MOVES.tsv** (logs/EXPECTED_ADD.tsv, logs/EXPECTED_DROP.tsv): 0x00B96920 ends as `agree_descriptive`, not as `agree_std`, because descriptive_names.tsv has a one-source line for its name at HEAD and no PDB has it; 0x009D3A20 and 0x00A97F70 stay `agree_descriptive` and do not move. respell_batch.py predicts from the name alone and does not read descriptive_names.tsv or DESCRIPTIVE.tsv. 0x00B96760 ends as `agree_pdb`: FableWin.pdb and Ego_d.pdb have the name, letter by letter.

**Eight rows give up classes of their own** for the shared headers: 0x0075C040, 0x007B5210, 0x0081D9F0, 0x009D4010, 0x00B83FC0 and 0x00B98170, each a `resize` with a vector written out by hand, are one explicit instance of the shared vector now, with the element of its shared header (engine/C3DVector.h, engine/CCrimeWaitingForBribe.h, engine/CSkeletalMorphs.h, engine/CBankFile.h, engine/CCountedPointer.h). 0x00B21E90 and 0x00B22100, DatabaseSerialise and ReadBinary of CSplineRandomOffsetData, take CPSCSplineBase, CCharString, CPersistContext and CDataInputStream from their headers. No new switch was needed; the instructions of all eight are the same as before. engine/CPSCSplineBase.h gets one line, the declaration of ReadBinary.

**Three rows still declare a function in namespace std**, 0x00A91640, 0x00BCD660 and 0x00BCDEE0: each says of one or two instances that they are called and not expanded, because Fable.exe calls them at their homes (0x00A964C0, 0x00A97040, 0x00442770, 0x00BCD8F0). No body is written there. The headers have no switch for these instances.

**Comments only:** 0x00B13530, 0x00A985A0 and 0x0080FD90; the last one called the member protected after the PDBs, and that sentence goes. In 0x0067EF00, 0x007AFE20, 0x007B9B40 and 0x00F281E0 the explicit instance is written without opening namespace std.

**0x00BCD660, CEngineInternalPrimitiveWeaponTrail::Update,** stands on a new shared header, engine/CEngineInternalPrimitiveWeaponTrail.h, made from the class records of Ego_r.pdb and FableWin.pdb, on engine/CEnginePrimitiveWeaponTrail.h, and on the shared vector and list.

**0x00BCDEE0, the one-argument resize of the two tracks,** wrote the vector out by hand and had a stand-in for the two-argument resize with 73 bytes, for 98 in Fable.exe. It uses the shared vector now. Its copy of the two-argument resize equals the home 0x00BCDE70 and its copy of the fill insert equals the home 0x00BCDCA0 (comdat_cmp.py: IDENTICAL, 98 and 308 bytes). Both homes stay as they are at HEAD.

**The six of the scene grid**, 0x00B95F60, 0x00B96150, 0x00B96280, 0x00B96760, 0x00B97CB0 and 0x00B97E90: the two copies, the two fills, the overflow and the fill insert of `vector<CCountedPointer<CEngineSceneGrid> >`. Their caller 0x00B98170 is its `resize`. They stand on stlport/fable_containers.h and engine/CCountedPointer.h now, with switches that are at HEAD already, and equal Fable.exe. The element is named after the callers: 0x00B98170 and CEngineSceneMap::ResizeLevels (0x00B94540). FableWin.pdb and Ego_d.pdb list one of the six, `std::fill` 0x00B96760 (Engine_Scene_Grid.obj in FableWin.pdb), and no PDB the other five.

**0x00B94540, CEngineSceneMap::ResizeLevels, loses its flag.** Its object holds a copy of the overflow function of this vector. While the home 0x00B97CB0 had a made-up name nobody saw that the copy was wrong: 318 bytes, for 218 in the home. With two of the switches of the home, both at HEAD, the copy is equal and the row's own function, 664 bytes, is equal without /d2inlT150 (CATALOG_EDITS.tsv takes the flag away). Tried before: other values of the flag, T110 to T300 and /d2inlS60 to S500, leave the copy at 318 or change the function; the two switches together with the flag leave it at 318.

**0x00F28100, `vector<CArenaWaveDef>::resize(n, x)`,** takes the name with which its landed caller 0x00F280A0 calls it. It calls the fill insert 0x00F281E0 of this kit, so its old text with a class of its own could not stay.

**0x00442770 is `vector<float>::resize`, not `vector<unsigned int>::resize`.** The old name came from the catalog label only. The fill insert it calls, 0x00441020, is landed as that of `vector<float>`, and every landed caller names float: 0x0043B570 (CPlayerGui), 0x00464D23 (GFSerialiseVectorBinaryIn<float>), 0x0049BA70 (CFrameRateSmoother), 0x007020D0, 0x00887830 and 0x00BCD660. Ego_r.pdb and FableWin.pdb have the member with the value by copy (`QAEXIM@Z`); the reference is what STLport has and what the callers spell. The old text compiled to the same bytes with a local vector class; the new one is an instance of the shared vector.

**Binding lines that go** (TABLE_CHANGES.tsv): the protected spelling of `_M_fill_insert` in the callers 0x0067F220, 0x007B00C0, 0x007B9EC0 and 0x00A90D60, `_M_fill_insert` of `vector<unsigned int>` for 0x00442770, `CNativeVector12<float>::resize` for 0x00BCD660, the two members of CRetailVector_elem60 for 0x00F28100 and the seven lines with CUnprovenPointee_00b97cb0 for 0x00B97CB0 and 0x00B97E90.

**/Gr for 0x00BCD660 and 0x00BCDEE0** (CATALOG_EDITS.tsv): the homes of the helpers they call take their arguments in ecx and edx in Fable.exe, as for 0x0075BB00, which has the flag at HEAD. An example is the call at 0x00BCDD93 in 0x00BCDCA0, which gives `std::fill` 0x00BCD8F0 its two pointers in ecx and edx.

**Tests.** Fifteen tests change. Ten are written anew and link the row's object: those of 0x00BCD660 and 0x00BCDEE0, of the six of the scene grid, of 0x00F28100 and of 0x00442770. The old ones were models. 32 controls were run on these ten, each with one error in the function, and the tests failed on every one of them. In the tests of 0x0075BB00, 0x0075C040, 0x0081D9F0, 0x00B83FC0 and 0x00B98170 only the word `protected` goes. The other fifteen rows keep their tests.

**Comments.** The comments that called the member protected are mended in the texts of the kit; they name the line of STLport 4.6 now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: five new lines and two with the new spelling (0x009D3A20, 0x00A97F70), each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 38 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x007AFE20: `??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z` (home 0x004D6931, 30 bytes)
  - 0x007B9B40: `??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z` (home 0x0065D7BA, 30 bytes)
  - 0x00A91640: `?erase@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEPAVC3DVertex2@@PAV3@0@Z` (home 0x00A96A90, 81 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z` (home 0x0066E370, 318 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPoi` (home 0x00A97CE0, 318 bytes)
  - 0x00A91640: `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DClothPrimitive@@@@V?$allocator@V?$CCountedPointer@VC3DClothPrimitive@@@@@std@@@std@@IAEX` (home 0x00A97AB0, 318 bytes)
  - 0x00B94540: `??1CEngineSceneGrid@@UAE@XZ` (home 0x00B93E40, 27 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?ReleaseData@?$CCountedPointer@VCCardinalSpline@@@@QAEXXZ` (home 0x0075F060) in 0x00B13530
  - `??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z` (home 0x006F0810) in 0x00B13530, 0x00BCD660, 0x00BCDEE0
  - `??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z` (home 0x0075B8D0) in 0x00B13530, 0x00B21E90, 0x00B22100, 0x00BCD660, 0x00BCDEE0

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00B95FA0.
- Rows that still call one of these functions by another name (target: rows): 0x00442770: 0x007020D0, 0x00887830; 0x0075C040: 0x00B18110, 0x00B18390, 0x00B21DD0; 0x00B8FD40: 0x00B9D8E0, 0x00BAD670, 0x00BC7F70, 0x00BCBC00.
- 0x00BCD8F0 is `std::fill` for `CArray<C3DVector>`: its caller 0x00BCDCA0 has that name already. It should take the name and the shared template instead of its local class CElement12_0075b8d0.
- **Three homes keep a name that is not the one their callers use**: 0x00819440 (Copy_SElement12), 0x00B95FA0 (UninitFillN_CCountedPointer_00b95fa0) and 0x00B967C0 (Move_CountedPointer), all three STLport functions of a vector. The bodies are equal. calltgt.py stops on five calls to them, and twoname.py on 0x00B95FA0, because it goes by the names; both cases were read and let through by their exact text, for this kit alone. HEAD had two names for them already; the kit only puts the real class CEngineSceneGrid in place of the made-up CUnprovenPointee_00b97cb0. The three take the names of the template in the kit C_HOMENAME_4.
- 0x006F0810 and 0x0075B8D0 have two names each: the copy constructor and the assignment of `vector<C3DVector>` (their rows) and of `CArray<C3DVector>` (the binding lines of 0x00BD8B30 and 0x00B21DD0). The name of the vector is the right one. CArray derives from the vector and adds no data, and FableWin.pdb has CArray's assignment without a source line, so the compiler makes it; expanded in a caller, it leaves the call of the vector's function. The two callers have a CArray of their own without the base class and so call it by the wrong name. They should use engine/CArray.h.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 108.
- Behaviour tests (`logs/kit_tests.log`): 108 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 108 rows pass, 0 stop.
- Call targets (step 4c): C_FILLINSERT_1: 1262 references, 0 BAD, 0 BAD VALUE, 8 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_FILLINSERT_1: 108 rows read, 365 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 108 row objects, 0 clashes; 22 new self names, 36 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 4 (the four unused copies of PK_DEBT.tsv, see on top); NONAME lines 5, all five the call of _M_fill_insert 0x0075BB00 in copies of resize by its public name, which HEAD does not have yet.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_FILLINSERT_1 renamed homes 25 call sites 81 groups to look at 16
- Local classes (`local_models.py`): 40 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 724 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00B95F60, 0x00F28100, go from strong to pick-any: 2 template functions and members of class templates (0x00B95F60, 0x00F28100).
- Full gate, all steps, on this stage: GATES_PASS on b395fdb6c8 (`logs/land_check.log`).

## Landing

- Queue subject: land: std::vector::_M_fill_insert gets the access letter of STLport 4.6 in its seven homes, and its callers call it so (30 rows)
- Body: Three switches of stlport/fable_containers.h made _M_fill_insert a protected member. STLport 4.6 has it as a public one (stl/_vector.h line 370), and Fable.exe was built with STLport. The seven homes with the protected spelling (IAE) take the public one (QAE), and so do their callers. Two functions of the weapon trail, 0x00BCD660 and 0x00BCDEE0, stand on the shared vector now instead of classes of their own, and so do the six vector functions of the engine's scene grid. 0x00F28100 and 0x00442770, two resize functions, take the names their callers use.
