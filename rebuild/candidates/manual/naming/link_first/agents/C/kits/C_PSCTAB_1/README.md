# C_PSCTAB_1: the particle data bank, the particle and the particle components write their own class tables, 34 rows, one of them new

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

34 rows. 16 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PSCTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006E2550 | `void * CParticleUpdateParameters_scalar_deleting_destructor(CParticleUpdateParameters *...` | `void * NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AE8A80 | `NParticleEngine::CParticleEmitter * CParticleEmitterDatabase::GetEmitterTemplate_00ae8a...` | `NParticleEngine::CParticleEmitter const * NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long, bool) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF07A0 | `void CRightHandedSet::SetDefault(void)` | `void CRightHandedSet::SetIdentity(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00AF10C0 | `void * CParticleEmitter_scalar_deleting_destructor(CParticleEmitter *, int, unsigned int)` | `void * NParticleEngine::CParticleEmitter::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF11E0 | `int CParticleDataBank::GetDataFormatVersion(void)` | `unsigned long NParticleEngine::CParticleDataBank::GetDataFormatVersion(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF11F0 | `bool CParticleDataBank::IsDiskFile(int, int)` | `bool NParticleEngine::CParticleDataBank::IsDiskFile(unsigned long, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF1200 | `void T::Hook(int, int, int, int, int, int)` | `void NParticleEngine::CParticleDataBank::PrepareDataForInclusion(unsigned long, CArray<CCharString> const &, unsigned long, unsigned long, CDataOutputStream &, CDataOu...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF1280 | `CCategory * CParticleDataBank::GetEmitterInfo(long)` | `NParticleEngine::CParticleEmitterInfo * NParticleEngine::CParticleDataBank::GetParticleEmitterInfo(unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF16E0 | `void CParticleDataBank::NotifyBankSize(unsigned long, void *)` | `void NParticleEngine::CParticleDataBank::NotifyBankSize(unsigned long, CArray<CBankFileDataTypeCount> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF1B30 | `CParticleEmitterInfo * CopyBackward_ParticleEmitterInfo_00af1b30(CParticleEmitterInfo *...` | `NParticleEngine::CParticleEmitterInfo * std::__copy_backward<NParticleEngine::CParticleEmitterInfo *, NParticleEngine::CParticleEmitterInfo *, int>(NParticleEngine::CP...` | no PDB (another library there); STLport 4.6, called under this name by the landed 0x00AF2010 |
| 0x00AF1CE0 | `NParticleEngine::CParticleEmitterInfo * Copy_ParticleEmitterInfo_00af1ce0(NParticleEngi...` | `NParticleEngine::CParticleEmitterInfo * std::__copy<NParticleEngine::CParticleEmitterInfo *, NParticleEngine::CParticleEmitterInfo *, int>(NParticleEngine::CParticleEm...` | no PDB (another library there); STLport 4.6, called under this name by the landed 0x00AF2170 |
| 0x00AF21E0 | `void * CParticleDataBank_scalar_deleting_destructor(CParticleDataBank *, int, unsigned ...` | `void * NParticleEngine::CParticleDataBank::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF7B40 | `void * CParticle_scalar_deleting_destructor(NParticleEngine::CParticle *, int, unsigned...` | `void * NParticleEngine::CParticle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AFE5A0 | `void * CPSCRenderSprite_scalar_deleting_destructor(CPSCRenderSprite *, int, unsigned int)` | `void * NParticleEngine::CPSCRenderSprite::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B05AD0 | `void * CPSCRenderMesh::ScalarDeletingDestructor(unsigned int)` | `void * NParticleEngine::CPSCRenderMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B0A140 | `void * CPSCSingleSprite_scalar_deleting_destructor(CPSCSingleSprite *, int, unsigned int)` | `void * NParticleEngine::CPSCSingleSprite::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x006E2500 | `NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::~CParticleUpdateParameters<unsigned long, u...` | 0x006E2550 |
| 0x009D5F80 | `CBankFileAsync::CBankFileAsync(void)` | 0x00AF1670 |
| 0x009D6490 | `CBankFileAsync::~CBankFileAsync(void)` | 0x00AF1600 |
| 0x009FC690 | `CResourceBank::~CResourceBank(void)` | 0x00AF1600 |
| 0x00AE9520 | `std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter>> * CVectorMap<long, CCountedPointer<NParticleEngin...` | 0x00AE89E0 |
| 0x00AE9580 | `std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter>> const * CVectorMap<long, CCountedPointer<NParticl...` | 0x00AE8A80 |
| 0x00AF10E0 | `NParticleEngine::CParticleEmitter::~CParticleEmitter(void)` | 0x00AF10C0 |
| 0x00AF1480 | `bool NParticleEngine::CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<NParticleEngine::CParticleEmitter> &, ...` | 0x00AE8A80 |
| 0x00AF1600 | `NParticleEngine::CParticleDataBank::~CParticleDataBank(void)` | 0x00AF21E0 |
| 0x00AF1D90 | `void std::__destroy_aux<NParticleEngine::CParticleEmitterInfo *>(NParticleEngine::CParticleEmitterInfo *, NParticleEn...` | 0x00AF15B0, 0x00AF1600 |
| 0x00AF2170 | `void std::vector<NParticleEngine::CParticleEmitterInfo>::resize(unsigned int, NParticleEngine::CParticleEmitterInfo c...` | 0x00AF16E0 |
| 0x00AFBBD0 | `NParticleEngine::CPSCRenderSprite::~CPSCRenderSprite(void)` | 0x00AFE5A0 |
| 0x00B017F0 | `NParticleEngine::CPSCRenderMesh::~CPSCRenderMesh(void)` | 0x00B05AD0 |
| 0x00B0A160 | `NParticleEngine::CPSCSingleSprite::~CPSCSingleSprite(void)` | 0x00B0A140 |
| 0x0125FFDC | `const NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::`vftable'` | 0x00AF0380 |
| 0x0129F380 | `const NParticleEngine::CParticleDataBank::`vftable'{for `CResourceBank'}` | 0x00AF1600 |
| 0x0129F38C | `const NParticleEngine::CParticleDataBank::`vftable'{for `CBankFileAsync'}` | 0x00AF1600, 0x00AF1670 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00AF1200 _gapscan -> NParticleEngine::CParticleDataBank.

**Not a plain rename.** The constructors and destructors of these classes stood on private copies of the classes with a few empty virtual functions, so the class tables they write were too short or stood under names no PDB has. The deleting destructors in slot 0 were free functions. CParticleDataBank had a different private copy in each of its files, with made-up base classes. A call through a missing slot would read the bytes behind the table. The kit has 34 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F598 | `CEnginePrimitiveHandle` | 1 | 1 | 0 | 1 | 0 | 0x006E2550 0x00AF0380 0x00AF10C0 0x00AFBBD0 0x00AFE5A0 0x00B017F0 0x00B05AD0 |
| 0x0123981C | `C3DPositionInterpolator` | 1 | 1 | 0 | 1 | 0 | 0x006E2550 0x00AF0380 0x00AF10C0 |
| 0x01239824 | `C3DOrientationInterpolator` | 1 | 1 | 0 | 1 | 0 | 0x006E2550 0x00AF0380 0x00AF10C0 |
| 0x0125FFDC | `?$CParticleUpdateParameters@KK@NParticleEngine` | 1 | 1 | 1 | 1 | 0 | 0x006E2550 0x00AF0380 0x00AF10C0 |
| 0x0129F348 | `NParticleEngine::CParticleEmitter` | 2 | 3 | 1 | 2 | 0 | 0x006E2550 0x00AF0380 0x00AF10C0 |
| 0x0129F354 | `NParticleEngine::CParticleEmitterInfo::CEmitterData` | 10 | 2, 10 | 0, 2 | 10 | 0 | 0x00AF1480 0x00AF19A0 0x00AF1BD0 |
| 0x0129F380 | `6BCResourceBa::::NParticleEngine::CParticleDataBank` | 1 | 1 | 1 | 1 | 0 | 0x00AF1600 0x00AF1670 0x00AF2160 0x00AF21E0 |
| 0x0129F38C | `6BCBankFileAsy::::NParticleEngine::CParticleDataBank` | 21 | - | - | 21 | 0 | 0x00AF1600 0x00AF1670 0x00AF2160 0x00AF21E0 |
| 0x0129F4F0 | `NParticleEngine::CParticle` | 2 | 1, 2 | 1 | 2 | 0 | 0x00AF7A90 0x00AF7B40 0x00AF7B60 |
| 0x0129F644 | `?$CDynamicObjectHeap@$0JM@$0IDE@` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x00AF87C0 0x00AF8A70 |
| 0x0129F67C | `NParticleEngine::CPSCRenderSprite` | 32 | 1 | 0 | 32 | 0 | 0x00AFBBD0 0x00AFE5A0 |
| 0x0129F96C | `NParticleEngine::CPSCRenderMesh` | 32 | 1 | 0 | 32 | 0 | 0x00B017F0 0x00B05AD0 |
| 0x0129FB84 | `NParticleEngine::CPSCSingleSprite` | 32 | 1 | 0 | 32 | 0 | 0x00B09360 0x00B0A140 |

**Renamed homes.** 16 homes change their name. 14 of the new names are in the PDBs. Not in this spelling in a PDB: 0x00AF1B30 0x00AF1CE0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x006E2550 | `?CParticleUpdateParameters_scalar_deleting_destructor@@YIPAXPAUCParticleUpdateParameters@@HI@Z` | `??_G?$CParticleUpdateParameters@KK@NParticleEngine@@UAEPAXI@Z` |
| 0x00AF07A0 | `?SetDefault@CRightHandedSet@@QAEXXZ` | `?SetIdentity@CRightHandedSet@@QAEXXZ` |
| 0x00AF10C0 | `?CParticleEmitter_scalar_deleting_destructor@@YIPAXPAUCParticleEmitter@@HI@Z` | `??_GCParticleEmitter@NParticleEngine@@UAEPAXI@Z` |
| 0x00AF11E0 | `?GetDataFormatVersion@CParticleDataBank@@QAEHXZ` | `?GetDataFormatVersion@CParticleDataBank@NParticleEngine@@MAEKXZ` |
| 0x00AF11F0 | `?IsDiskFile@CParticleDataBank@@QAE_NHH@Z` | `?IsDiskFile@CParticleDataBank@NParticleEngine@@MAE_NKK@Z` |
| 0x00AF1200 | `?Hook@T@@QAEXHHHHHH@Z` | `?PrepareDataForInclusion@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCCharString@@@@KKAAVCDataOutputStream@@1@Z` |
| 0x00AF1280 | `?GetEmitterInfo@CParticleDataBank@@QAEPAUCCategory@@J@Z` | `?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z` |
| 0x00AF16E0 | `?NotifyBankSize@CParticleDataBank@@QAEXKPAX@Z` | `?NotifyBankSize@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z` |
| 0x00AF1CE0 | `?Copy_ParticleEmitterInfo_00af1ce0@@YIPAVCParticleEmitterInfo@NParticleEngine@@PBV12@0PAV12@ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@H@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00AF21E0 | `?CParticleDataBank_scalar_deleting_destructor@@YIPAXPAUCParticleDataBank@@HI@Z` | `??_GCParticleDataBank@NParticleEngine@@UAEPAXI@Z` |
| 0x00AF7B40 | `?CParticle_scalar_deleting_destructor@@YIPAXPAVCParticle@NParticleEngine@@HI@Z` | `??_GCParticle@NParticleEngine@@UAEPAXI@Z` |
| 0x00AFE5A0 | `?CPSCRenderSprite_scalar_deleting_destructor@@YIPAXPAUCPSCRenderSprite@@HI@Z` | `??_GCPSCRenderSprite@NParticleEngine@@UAEPAXI@Z` |
| 0x00B05AD0 | `?ScalarDeletingDestructor@CPSCRenderMesh@@QAEPAXI@Z` | `??_GCPSCRenderMesh@NParticleEngine@@UAEPAXI@Z` |
| 0x00B0A140 | `?CPSCSingleSprite_scalar_deleting_destructor@@YIPAXPAUCPSCSingleSprite@@HI@Z` | `??_GCPSCSingleSprite@NParticleEngine@@UAEPAXI@Z` |
| 0x00AF1B30 | `?CopyBackward_ParticleEmitterInfo_00af1b30@@YIPAUCParticleEmitterInfo@@PAU1@00ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy_backward@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@H@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00AE8A80 | `?GetEmitterTemplate_00ae8a80@CParticleEmitterDatabase@@QAEPAVCParticleEmitter@NParticleEngine@@JJ@Z` | `?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QBEPBVCParticleEmitter@2@J_N@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x0129F380 | `??_7CParticleDataBank@NParticleEngine@@6BCBankSecondaryBase@@@` | `??_7CParticleDataBank@NParticleEngine@@6BCResourceBank@@@` | 0x00AF1600 |
| 0x0129F38C | `??_7CParticleDataBank@NParticleEngine@@6BCBankFile@N_009d5f80@@@` | `??_7CParticleDataBank@NParticleEngine@@6BCBankFileAsync@@@` | 0x00AF1670 |
| 0x0129F38C | `??_7CParticleDataBank@NParticleEngine@@6BCBankFile@N_009d6490@@@` | `??_7CParticleDataBank@NParticleEngine@@6BCBankFileAsync@@@` | 0x00AF1600 |

**Deleting destructors.** 7 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x006E2550 0x00AF10C0 0x00AF21E0 0x00AF7B40 0x00AFE5A0 0x00B05AD0 0x00B0A140. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x006E2550 | CParticleUpdateParameters | none |
| 0x00AE89E0 | CBankPointer CEmitterVectorMap CParticleDataBank CParticleEmitterDatabase CParticleEmitterInfo CSymbolMap SEmitterEntry | none |
| 0x00AE8A80 | CBankPointer CCountedItem CEmitterMap CEmitterPointer CParticleDataBank CParticleEmitterDatabase CParticleEmitterInfo SCountBlock SEmitterEntry | none |
| 0x00AF0380 | C3DBoundingSphere C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CCharString CMatrix3x4 CParticleEmitter CParticleSystemPtr CParticleUpdateParamDesc CParticleUpdateParameters CRightHandedSet CVector CVectorMap | none |
| 0x00AF07A0 | CRightHandedSet | none |
| 0x00AF10C0 | CParticleEmitter | none |
| 0x00AF11E0 | CParticleDataBank | none |
| 0x00AF11F0 | CParticleDataBank | none |
| 0x00AF1200 | T | none |
| 0x00AF1280 | CCategory CParticleDataBank | none |
| 0x00AF1480 | CBankFileAsyncData CEmitterData CIVCountedPointer CParticleEmitterInfo CResource | none |
| 0x00AF15B0 | CArray CBankFile CParticleDataBank __false_type random_access_iterator_tag | none |
| 0x00AF1600 | CArray CBankFile CBankSecondaryBase CParticleDataBank __false_type | none |
| 0x00AF1670 | CArray CBankFile CCharString CParticleDataBank CResourceBank CResourceList CSymbolMap _STLP_alloc_proxy | none |
| 0x00AF16E0 | CParticleDataBank CParticleEmitterInfo CParticleEmitterInfoArray | none |
| 0x00AF1B30 | CIVCountedPointeeBase CIVCountedPointer CParticleEmitterInfo random_access_iterator_tag | none |
| 0x00AF1CE0 | CIVCountedPointeeBase CIVCountedPointer CParticleEmitterInfo random_access_iterator_tag | none |
| 0x00AF2010 | CIVCountedPointer CParticleEmitterInfo _STLP_alloc_proxy _Vector_base __false_type allocator random_access_iterator_tag vector | none |
| 0x00AF2160 | CArray CBankFile CBankSecondaryBase CParticleDataBank __false_type | none |
| 0x00AF21E0 | CParticleDataBank | none |
| 0x00AF7A90 | CBaseClassNonCopyable CLongArrayArray CParticle CPrimitiveHandleArray CRandomAcceleration CRandomAccelerationScopedPtr | none |
| 0x00AF7B40 | CParticle | none |
| 0x00AF7B60 | CBaseClassNonCopyable CEnginePrimitiveHandle CParticle CRandomAcceleration scoped_ptr | none |
| 0x00AF87C0 | CDynamicObjectHeap CDynamicObjectHeapBase CObjectAllocatorBlockEntry CObjectEntry | none |
| 0x00AF8A70 | CDynamicObjectHeap CDynamicObjectHeapBase | none |
| 0x00AFBBD0 | CBaseClassNonCopyable CEnginePersistentPrimitiveBase CEnginePrimitiveHandle CIVCountedPointer CPSCBase CPSCRenderSprite | none |
| 0x00AFE5A0 | CPSCRenderSprite | none |
| 0x00B017F0 | CBaseClassNonCopyable CEnginePersistentPrimitiveBase CEnginePrimitiveHandle CIVCountedPointer CPSCBase CPSCRenderMesh | none |
| 0x00B05AD0 | CPSCRenderMesh | none |
| 0x00B09360 | CEnginePrimitiveSpriteTrail CPSCSingleSprite CPSCSplineBase CRGBColour | none |
| 0x00B0A140 | CPSCSingleSprite | none |

**New headers** (one class each):

- engine/NParticleEngine_CParticleDataBank.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CParticle.h | FABLE_RETAIL_CPARTICLE_CTOR | declares the default constructor and the class's own operator new and operator delete | 0x00AF7A90 0x00AF7B60 |
| engine/CParticleEmitterDatabase.h | FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE_CONST | declares the const overload of GetEmitterTemplate, 0x00AE8A80 | 0x00AE8A80 |
| engine/CRightHandedSet.h | FABLE_RETAIL_CRIGHTHANDEDSET_SETIDENTITY | declares SetIdentity 0x00AF07A0 | 0x00AF0380 0x00AF07A0 |
| engine/NParticleEngine_CParticleEmitterInfo.h | FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE | declares GetEmitterTemplate, BeginLoading and the two loading functions of CEmitterData | 0x00AE89E0 0x00AE8A80 0x00AF1480 |

**The particle data bank.** engine/NParticleEngine_CParticleDataBank.h is new: the class with its two bases CBankFileAsync and CResourceBank, its members and the access of its functions as in Ego_r.pdb. The eight rows of the class use it. Both class tables come out whole: 0x0129F38C with 21 slots and 0x0129F380, the entry of the CResourceBank part. Their names in Ego_d.pdb are `??_7CParticleDataBank@NParticleEngine@@6BCBankFileAsync@@@` and `...6BCResourceBank@@@`; HEAD had them under `6BCBankFile@N_009d6490@@@`, `6BCBankFile@N_009d5f80@@@` and `6BCBankSecondaryBase@@@`, which no PDB has.

**New row 0x00AF1550.** `CParticleEmitterInfo::BeginLoading()`, 94 bytes (`NEW_ROWS.tsv`, `BOUNDS.tsv`). It lies in the manifest gap after 0x00AF1480, with int3 bytes before and after. Ego_r.pdb, FableWin.pdb and Ego_d.pdb have the name. The body stands in the file of 0x00AF1480, and the new file includes that one.

**A constructor that Fable.exe never calls.** 0x00AF19A0, the constructor of `CEmitterData`, is expanded in both of its callers, 0x00AF1480 and 0x00AF1550. It is written outside the class in the file of 0x00AF1480, before its first use: the compiler then expands it and still writes the function itself as a strong one, as at HEAD.

**Names.** `CRightHandedSet::SetIdentity` (0x00AF07A0) stands in FableWin.pdb and Ego_d.pdb; "SetDefault" stood in no PDB, and its line in descriptive_names.tsv goes. The only caller at HEAD, 0x00AF0380, is in the kit. `GetParticleEmitterInfo` (0x00AF1280) and `PrepareDataForInclusion` (0x00AF1200) have their parameters from the PDBs. 0x00AF1CE0 is the compiler's name of the STLport template `__copy` for CParticleEmitterInfo; that library is in none of the PDBs. The same holds for 0x00AF1B30, `__copy_backward`: the object of 0x00AF16E0 writes it with the same 111 bytes, under the spelling by which the landed 0x00AF2010 calls it already (reloc_bindings.tsv), while the row itself had the name `CopyBackward_ParticleEmitterInfo_00af1b30`. The row includes the file of 0x00AF16E0 now. 0x00AF1CE0 had two bindings, from 0x00AF15B0 and from 0x00AF2170; the spelling of 0x00AF2170 is the one that stays. Three bindings go with their only witness: `?SetDefault@CRightHandedSet@@QAEXXZ`, the second name `?__copy@@YIPAVCParticleEmitterInfo@...` of 0x00AF1CE0, and `?Resize@CParticleEmitterInfoArray@@...` of 0x00AF2170.

**0x00AF2010, `_M_fill_insert` of the same vector, gives up its own model.** Its file had a local copy of the vector and of `__copy_backward`. At HEAD its object used that copy, 113 bytes where Fable.exe has 111 at 0x00AF1B30, so this was a real difference and not only a second name. The object of 0x00AF16E0 writes 0x00AF2010 from the shared STLport vector, 318 equal bytes with every call to the address Fable.exe calls, and the row includes that file now. Its caller 0x00AF2170 stays as it is: it declares `_M_fill_insert`, `__copy` and `__destroy_aux` under the names that 0x00AF2010, 0x00AF1CE0 and 0x00AF1D90 have, and defines none of them.

**`NotifyBankSize`** (0x00AF16E0) calls `resize` 0x00AF2170 of the shared STLport vector instead of a made-up array class. The switches of `fable_containers.h` that it sets keep the vector's helpers out of line as Fable.exe has them (0x00AF1AA0, 0x00AF1C10, 0x00AF1C70, 0x00AF1E90, 0x00AF2010), and all copies in the object equal their homes.

**0x00AF1B30 and 0x00AF1CE0 are pick-any in the objects now.** Both are template functions of STLport (`__copy_backward` and `__copy` for CParticleEmitterInfo), and VC7.1 writes every template function as a pick-any section, so the linker takes one of the equal copies. At HEAD their files defined them as ordinary functions. The object of 0x00AF16E0 writes 0x00AF1B30, that of 0x00AF15B0 writes 0x00AF1CE0; the two rows include these files.

**Four names with another signature in the PDBs.** The PDB builds use another vector than Fable.exe: `LowerBound` of the emitter map (0x00AE9520, 0x00AE9580) gives an iterator class back there and a pointer here, `resize` (0x00AF2170) has one parameter there and two here, and the adjustor in the name of 0x00AF2160 follows from the size of the class (WBGE here, WBNI, WBOA and WCCI in the three PDBs). 0x00AE9520, 0x00AE9580 and 0x00AF2170 are landed homes and keep their names.

**0x009CC9F0 is left out.** An earlier draft of this kit had `CBankFile::PrepareDataForInclusion`. C_BANKFILE_1 has landed it since, with the same name from the PDBs and as slot 16 of the class table 0x0129B54C, so nothing is left to do there.

**Bank header.** The kit includes engine/CBankFile.h and engine/CResourceList.h and edits neither. 0x00AF1670 sets the switch `FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY`, which CResourceList.h has since C_BANKFILE_1.

**Both callers of 0x00AF1280 are in the kit.** 0x00AE89E0 and 0x00AE8A80 called it as `GetEmitterInfo(long)`; they call `GetParticleEmitterInfo(unsigned long)` now, so the address has one name. Their local models of the database, the map, the counted pointer, the emitter info and the bank are gone; the classes come from the shared headers. 0x00AE8A80 had the made-up name `GetEmitterTemplate_00ae8a80`. It is the const overload, `?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QBEPBVCParticleEmitter@2@J_N@Z`, which stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The reason for const in Fable.exe: 0x00AE8A80 calls the const lower bound of the map, 0x00AE9580 (at 0x00AE8B23), where the other overload, 0x00AE89E0, calls 0x00AE9520 (at 0x00AE8A4B). engine/CParticleEmitterDatabase.h gets one switch with this declaration, off by default.

**Three more calls of 0x00AF1CE0** stand in functions that have no row yet: 0x00AF1D70 (call at 0x00AF1D7C), 0x00AF1E50 (at 0x00AF1E68) and 0x00AF1FD0 (at 0x00AF1FE4). Lists that take the nearest row before a call name them 0x00AF1D50, 0x00AF1D90 and 0x00AF1E90; those three rows do not call it.

**0x00AF7B60, `~CParticle`, joins the kit.** Its file had a local model of CParticle without the class's own operator delete, so its object wrote a copy of the deleting destructor 0x00AF7B40 that gives the memory to the wrong function, and the class table in the object used that copy. The row now stands on engine/CParticle.h with the switches of the constructor 0x00AF7A90; its own 103 bytes, the copy and both slots of 0x0129F4F0 equal Fable.exe.

**CORRECTION, 2026-12-27, after the landing (820f2e037e): the next paragraph is wrong for two rows.** The new tests of 0x00AE89E0 and 0x00AE8A80 are not in the kit; both rows still have the old ones. Those of 0x00AF1550 and 0x00AF7B40 are in. The two missing ones come in C_TESTS_1.

**Tests.** 0x00AF1550 has a new test. The tests of 0x00AE89E0 and 0x00AE8A80 are new: the old ones held a copy of the text or a model of the function; the new ones run the function of the row's object, with and without a bank. 0x00AF7B40 has a new one too: the old one supplied the destructor and the operator delete of its own small class and no longer links, because the row's object holds the whole class table now. It checks the same: one call of the destructor, and the memory given back only with bit 0 of the flags. Every row's test was run with the new text and passes.

**Comments.** The head comments of the rows that moved to the shared headers name them now; what they said about local models went with the models.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00AF0380, 0x00AF1480, 0x00AF1600, 0x00AF1670, 0x00AF2160, 0x00AF7A90, 0x00AF7B60, 0x00AF87C0, 0x00AFBBD0, 0x00B017F0, 0x00B09360.
- Slot names against the homes: all 342 slots of the 13 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0125FFDC: 0x00AF4E10.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 34.
- Behaviour tests (`logs/kit_tests.log`): 34 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 33 rows pass, 0 stop.
- Call targets (step 4c): C_PSCTAB_1: 119 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PSCTAB_1: 34 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 34 row objects, 0 clashes; 21 new self names, 34 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PSCTAB_1 renamed homes 21 call sites 15 groups to look at 2
- Local classes (`local_models.py`): 34 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 398 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 9 homes, 0x006E2550, 0x00AF10C0, 0x00AF1B30, 0x00AF1CE0, 0x00AF21E0, 0x00AF7B40, 0x00AFE5A0, 0x00B05AD0, 0x00B0A140, go from strong to pick-any: 7 deleting destructors, 2 template functions and members of class templates (0x00AF1B30, 0x00AF1CE0).
- Full gate, all steps, on this stage: GATES_PASS on fd6a97b46b (`logs/land_check.log`).

## Landing

- Queue subject: land: class tables of the particle data bank, CParticle, CParticleEmitter and three particle components from the shared headers, and a new row 0x00AF1550 (34 rows, one of them new)
- Body: The objects of the kit hold 13 class tables, and all 13 equal Fable.exe slot by slot now; at HEAD ten of them were short, or had a wrong function in a slot, or stood under a name no PDB has, among them both tables of CParticleDataBank (0x0129F38C, 21 slots, and 0x0129F380). CParticleDataBank gets a shared header after the PDBs. CParticleEmitterInfo::BeginLoading (0x00AF1550) is a new row. Sixteen functions get their names from the PDBs or the shared templates, among them CRightHandedSet::SetIdentity (0x00AF07A0).
