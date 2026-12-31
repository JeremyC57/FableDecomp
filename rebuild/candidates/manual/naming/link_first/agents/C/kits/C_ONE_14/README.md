# C_ONE_14: 41 addresses with several names or a stand-in keep one

Account C kit. 49 rows, 18 thin rows that include one of them, 5 changed tests, 8 shared headers with new text behind 8 switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name.

**On top: open work and what needs reading**

- **OPEN WORK, 36 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"): 0x006DBA50 0x006EAB00 0x006F25A0 0x00749280 0x00811380 0x00828CD0 0x00953BC0 0x009AE6B0 0x009C5310 0x009C7150 0x009C76D0 0x009C7850 0x00A45410 0x00A46460 0x00A85740 0x00A85870 0x00AA8F40 0x00AD84D0 0x00AF5330 0x00AF6ED0 0x00B20B10 0x00B2F8E0 0x00BD8A10 0x00BD8D00 0x00C10BA0 0x00C113B0 0x00C11430 0x00C114B0 0x00C115D0 0x00C11650 0x00C11C00 0x00C27760 0x00C27890 0x00C35CA0 0x00CFD6C0 0x00D6AEA0. These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv).
- **8 rows change in names only** and keep the old test too: 0x00680460 0x00726610 0x00748AF0 0x008F2AE0 0x009BAA70 0x009C5110 0x009C6D60 0x00C21E20.
- **Five tests are changed.** 0x008077B0 stands in an unnamed namespace: its test includes the row's own source and calls the class there. 0x00B21630, 0x00C1C030, 0x00C35D50 and 0x00C49650 take the new names.
- **18 thin rows join because they include the text of a row of the kit** (17 unwind rows and the deleting destructor 0x00953960); their own text is as at HEAD: 0x00953960 0x01211464 0x01211518 0x0121152A 0x0121153C 0x01211560 0x01211572 0x0121161C 0x012133F6 0x012133FE 0x01213406 0x01213429 0x01215B9A 0x01215BA2 0x01215BAD 0x01215BB8 0x01215BC3 0x01215BCB.
- **0x006EAB00 and 0x00749280 join because a home of the kit gets its name and they hold a used copy of it with other bytes** (0x006F25A0 and 0x00748AF0). Both used local classes; with the shared headers their copies equal the homes.
- **0x00AF56E0 `CParticleSystem::DeleteAllParticles` is left out.** Its bytes come out only when the compiler sees the body of `ClearParticle` 0x00AF5090. That is an ordinary function of particle_system.cpp (FableWin.pdb, lines 580-597), so a copy in this row would be a second definition of a strong function. The row stays as at HEAD and still has 0x00AF5090 under the old spelling of the list iterator; 0x00AF5090 keeps two spellings until both rows are one file text.
- **Local classes without a shared header (4):** 0x00811380 CIsEventOfTypeAfterFrame; 0x00726610 CApplyAdditionalPlayerImpulseIfTooClose; 0x008077B0 CThingFilter_ViableProjectileAimingTarget; 0x00D6AEA0 CScriptThingView, which stood there before (it keeps the call of IsAlive in the inner loop virtual; a reference and a small inline function were each tried in its place, both times the own function differs).
- **Casts:** no row has a cast more than at HEAD (measured). Eight rows of the sound library have reinterpret_cast in changed lines. 0x00C113B0 0x00C11430 0x00C114B0 0x00C115D0 0x00C11650 0x00C11C00 reach the event set of `CSoundEventManager` through it: the shared class gives that member as bytes (EventSetStorage) in the branch these rows use. 0x00C10BA0 does the same for the member Resources (`CAudioResources`), 0x00C11650 passes its int reference to a function that takes a long pointer, and 0x00C21E20 hands the address of the key to virtual slot 17 and calls that slot on itself.
- **Copies without a home: 308 in 31 rows** (logs/COPY_NOHOME.tsv). Same bytes found in Fable.exe: 139 (no proof of the name); not found: 46; too short to search: 123.
- The five rows 0x006FB9C0 0x006FBD60 0x006FBFD0 0x006FC070 0x006FCB90 of the plan are not here: they landed with C_ONE_09 (12a66c59a9).

**New inline controls** (each one taken out once and measured on the row's object)

- 0x006DBA50: optimize "s" round the specialised `clear` of the tree of map<long, CDefString>; without it its unused copy differs from its home 0x004DB88A. FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY; without it the used copy of `_M_erase` differs from its home 0x004DA27F.
- 0x009AE6B0: FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY; without it the unused copies of `CDefPointer<CDefClassBase>::Release` and of its destructor differ from their homes 0x00485033 and 0x0048550C. FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY; without it the used copy of `map::operator[]` differs from its home 0x009B7BC0. FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE_INLINE; without it the own function differs. The body of `GetPDefFromGlobalIndex` 0x009ADA10 (an ordinary function of the same retail file) is written out in the row.
- 0x009C6D60: the inline body of `CFileInstaller::CBufferChunk::~CBufferChunk`; without it the own function (`__destroy_aux`, which expands it) does not come out.
- 0x009C7850: the inline body of the constructor of `CBufferChunk`; without it the own function (`resize`) does not come out.
- 0x00A45410: `CCountedPointer<C3DSkeletalMorphParameter>::ReleaseData` written out as a specialisation; without it its unused copy differs from its home 0x00786AA0.
- 0x006DBA50: the inline body of `CPersistTraits<CDefString>::TransferBinaryIn`; without it the own function does not come out.
- 0x009C5310: FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; without it the used copies of `erase` and `resize` differ from their homes 0x009C7150 and 0x009C7850.
- 0x009C7850: FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE; without it the used copy of `erase` differs from its home 0x009C7150. FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY; without it the used copies of `_M_insert_overflow` and `_M_fill_insert` differ from their homes 0x009C73E0 and 0x009C75A0.
- 0x00B2F8E0: FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS with FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27, which it needs; without it the unused copy of `vector<unsigned long>::erase` differs from its home 0x0046496F.
- 0x00CFD6C0 and 0x00D6AEA0: FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE and the inline bodies of the constructor and destructor of `CIsThingAlive`; without either the own function differs. The script things are assigned through their counted pointer (`.PImp = ... .PImp`); with a plain assignment of `CScriptThing` the own function differs. `CCountedPointer<CScriptThing>::operator=` 0x00704580 is only declared; that is not needed for the bytes, it keeps one more copy of it out of the object.
- 0x00CFD6C0: the inline body of `CScriptThing::GetAngleXY`; without it the own function differs.
- Written first and taken out again, because the object is as good without them: forceinline in 0x006DBA50, FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE in 0x009C76D0, FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY in 0x00AD84D0.

## 1. What changes

50 rows. 23 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ONE_14.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00680460 | `void N00680460::_Push_heap(N00680460::SPair *, long, long, N00680460::SPair, N00680460:...` | `void std::__push_heap<std::pair<EReactionSpeechType, long> *, int, std::pair<EReactionSpeechType, long>, CKeyPairCompareLess<EReactionSpeechType, long>>(std::pair<ERea...` | descriptive: best-evidence:header-template-instance |
| 0x006DBA50 | `void GFSerialiseMapBinaryIn<CDefString, long, std::less<long>>(CMemoryDataInputStream &...` | `void GFSerialiseMapBinaryIn<CDefString, long, std::less<long>>(CMemoryDataInputStream &, std::map<long, CDefString, std::less<long>> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F25A0 | `void std::vector<CUnprovenElement_006f25a0 *>::_M_insert_overflow(CUnprovenElement_006f...` | `void std::vector<CDefendingCombatantInfo::CProng *>::_M_insert_overflow(CDefendingCombatantInfo::CProng **, CDefendingCombatantInfo::CProng *const &, std::__true_type ...` | descriptive: one-source:caller-binding |
| 0x00726610 | `CApplyAdditionalPlayerImpulseIfTooClose for_each(CThingCreatureBase **, CThingCreatureB...` | `CApplyAdditionalPlayerImpulseIfTooClose std::for_each<CThingCreatureBase **, CApplyAdditionalPlayerImpulseIfTooClose>(CThingCreatureBase **, CThingCreatureBase **, CAp...` | descriptive: best-evidence:header-template-instance |
| 0x00748AF0 | `SThingPointerRecord10 * Copy_SThingPointerRecord10_00748af0(SThingPointerRecord10 const...` | `std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> * std::__copy<std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus> *, std::pair<...` | descriptive: best-evidence:header-template-instance |
| 0x008077B0 | `bool CThingFilter_ViableProjectileAimingTarget::operator()(CThing *) const` | `bool `anonymous namespace'::CThingFilter_ViableProjectileAimingTarget::operator()(CThing const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00828CD0 | `SPairLongCountedPointer * Copy_PairLongCountedPointer_00828cd0(SPairLongCountedPointer ...` | `std::pair<long, CCountedPointer<CRegionConnectionNode>> * std::__copy<std::pair<long, CCountedPointer<CRegionConnectionNode>> *, std::pair<long, CCountedPointer<CRegio...` | descriptive: one-source:caller-binding |
| 0x009BAA70 | `void fn_009baa70(IC *)` | `void CPersistContext::InitClearMode(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009C6D60 | `void std::__destroy_aux(CFileInstaller::CBufferChunk *, CFileInstaller::CBufferChunk *,...` | `void std::__destroy_aux<CFileInstaller::CBufferChunk *>(CFileInstaller::CBufferChunk *, CFileInstaller::CBufferChunk *, std::__false_type const &)` | descriptive: best-evidence:header-template-instance |
| 0x009C7150 | `CBufferChunk_009c7150 * CRetailVector_CBufferChunk::erase(CBufferChunk_009c7150 *, CBuf...` | `CFileInstaller::CBufferChunk * std::vector<CFileInstaller::CBufferChunk>::erase(CFileInstaller::CBufferChunk *, CFileInstaller::CBufferChunk *)` | descriptive: best-evidence:header-template-instance |
| 0x009C76D0 | `void CArray<SStringPair8>::DeallocateMemory(void)` | `void CArray<CFileInstaller::CBufferChunk>::DeallocateMemory(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009C7850 | `void std::vector<CFileInstaller::CBufferChunk>::resize(unsigned int)` | `void std::vector<CFileInstaller::CBufferChunk>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A46460 | `CCountedPointer * Move_CountedPointer_00a46460(CCountedPointer *, CCountedPointer *, CC...` | `CCountedPointer<C3DSkeletalMorphParameter> * std::__copy<CCountedPointer<C3DSkeletalMorphParameter> *, CCountedPointer<C3DSkeletalMorphParameter> *, int>(CCountedPoint...` | descriptive: one-source:caller-binding |
| 0x00AA8F40 | `CCountedPointer * Move_CountedPointer_00aa8f40(CCountedPointer *, CCountedPointer *, CC...` | `CCountedPointer<CChunkedFileChunk> * std::__copy<CCountedPointer<CChunkedFileChunk> *, CCountedPointer<CChunkedFileChunk> *, int>(CCountedPointer<CChunkedFileChunk> *,...` | descriptive: one-source:caller-binding |
| 0x00AF5330 | `std::_List_iterator<std::_List_val<NParticleEngine::CParticle *>> NParticleEngine::CPar...` | `std::_List_iterator<NParticleEngine::CParticle *, std::_Nonconst_traits<NParticleEngine::CParticle *>> NParticleEngine::CParticleSystem::DeleteParticle(std::_List_iter...` | descriptive: best-evidence:header-template-instance |
| 0x00AF6ED0 | `PairPSCTypeComponentInstance * Copy_PairPSCTypeComponentInstance_00af6ed0(PairPSCTypeCo...` | `std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> * std::__copy<std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> *, st...` | descriptive: best-evidence:header-template-instance |
| 0x00B20B10 | `void CSplinePosParamData::WriteToFile(CDataOutputStream &) const` | `void NParticleEngine::CPSCSplineBase::CSplinePosParamData::WriteBinary(CDataOutputStream &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD8A10 | `void CRetailTree_erase00bd8a10::Erase(CRetailTree_erase00bd8a10::node *)` | `void std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector>>, std::_Select1st<std::pair<unsigned long const, CArray<C3DVector>>>, std::less<unsi...` | descriptive: best-evidence:header-template-instance |
| 0x00BD8D00 | `CRetailTree_00bd8b30 & CRetailTree_00bd8b30::operator=(CRetailTree_00bd8b30 const &)` | `std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector>>, std::_Select1st<std::pair<unsigned long const, CArray<C3DVector>>>, std::less<unsigned ...` | descriptive: best-evidence:header-template-instance |
| 0x00C1C030 | `unsigned long CAudioDevice::GetDefaultRate(void)` | `int CAudioResources::GetSampleRate(void)` | descriptive: best-evidence |
| 0x00C21E20 | `CObject * CLookupOwner_00c21e20::FindInChildThenSelf(long)` | `CSoundEvent * CSoundEventSet::FindInChildThenSelf(long)` | descriptive: best-evidence |
| 0x00C35CA0 | `_CODA_IsSourcePlaying@4` | `_CODA_SourceIsPlaying@4` | descriptive: one-source:gamecoda-sdk |
| 0x00C35D50 | `void Uninitialise(CMarkedBufferOwner_00c43810 *)` | `_CODA_SourceReleaseQueue@4` | descriptive: one-source:gamecoda-sdk |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004DA27F | `void std::_Rb_tree<long, std::pair<long const, CDefString>, std::_Select1st<std::pair<long const, CDefString>>, std::...` | 0x006DBA50 |
| 0x006DB450 | `std::pair<std::_Rb_tree_iterator<std::pair<long const, CDefString>, std::_Nonconst_traits<std::pair<long const, CDefS...` | 0x006DBA50 |
| 0x006F0810 | `std::vector<C3DVector>::vector<C3DVector>(std::vector<C3DVector> const &)` | 0x00953BC0 |
| 0x00704580 | `CCountedPointer<CScriptThing> & CCountedPointer<CScriptThing>::operator=(CCountedPointer<CScriptThing> const &)` | 0x00CFD6C0, 0x00D6AEA0 |
| 0x00811E20 | `std::_List_iterator<CCountedPointer<NEntityEvents::CEventBase>, std::_Const_traits<CCountedPointer<NEntityEvents::CEv...` | 0x00811380 |
| 0x00857520 | `void CCombatActionBase::Initialise(void)` | 0x008F2AE0 |
| 0x009B7BC0 | `CDefPointer<CDefClassBase> & std::map<unsigned long, CDefPointer<CDefClassBase>, std::less<unsigned long>>::operator[...` | 0x009AE6B0 |
| 0x009C75A0 | `void std::vector<CFileInstaller::CBufferChunk>::_M_fill_insert(CFileInstaller::CBufferChunk *, unsigned int, CFileIns...` | 0x009C7850 |
| 0x00A80EE0 | `std::vector<CANavQuadTreeNode *> & std::vector<CANavQuadTreeNode *>::operator=(std::vector<CANavQuadTreeNode *> const &)` | 0x00A85740, 0x00A85870 |
| 0x00A83D70 | `std::vector<std::list<C2DLineF>> & std::vector<std::list<C2DLineF>>::operator=(std::vector<std::list<C2DLineF>> const &)` | 0x00A85740, 0x00A85870 |
| 0x00A84940 | `std::vector<std::pair<unsigned __int64, std::list<C2DLineF>>, std::allocator<std::pair<unsigned __int64, std::list<C2...` | 0x00A85740, 0x00A85870 |
| 0x00AD3FB0 | `void std::_Rb_tree<float, std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction>>,...` | 0x00AD84D0 |
| 0x00AF5090 | `void NParticleEngine::CParticleSystem::ClearParticle(std::_List_iterator<NParticleEngine::CParticle *, std::_Nonconst...` | 0x00AF5330 |
| 0x00B20630 | `void NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::WriteBinary(CDataOutputStream &) const` | 0x00B21630 |
| 0x00B2F8B0 | `void CEnginePrimitiveOcclusionInfo::ClearHandles(void)` | 0x00B2F8E0 |
| 0x00BD8B30 | `std::_Rb_tree_node<std::pair<unsigned long const, CArray<C3DVector>>> * std::_Rb_tree<unsigned long, std::pair<unsign...` | 0x00BD8D00 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00680460 _global -> std, 0x006F25A0 std::vector -> std::vector<CDefendingCombatantInfo::CProng *, std::allocator<CDefendingCombatantInfo::CProng *>>, 0x00726610 _global -> std, 0x00748AF0 _global -> std, 0x00828CD0 _global -> std, 0x009BAA70 _global -> CPersistContext, 0x009C7150 std::vector<CFileInstaller::CBufferChunk> -> std::vector<CFileInstaller::CBufferChunk, std::allocator<CFileInstaller::CBufferChunk>>, 0x009C76D0 CArray<SStringPair8> -> CArray<CFileInstaller::CBufferChunk>, 0x009C7850 std::vector -> std::vector<CFileInstaller::CBufferChunk, std::allocator<CFileInstaller::CBufferChunk>>, 0x00A46460 _global -> std, 0x00AA8F40 _global -> std, 0x00AF6ED0 _global -> std, 0x00B20B10 CSplinePosParamData -> NParticleEngine::CPSCSplineBase::CSplinePosParamData, 0x00BD8A10 CRetailTree_erase00bd8a10 -> std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector>>, std::_Select1st<std::pair<unsigned long const, CArray<C3DVector>>>, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CArray<C3DVector>>>>, 0x00BD8D00 CRetailTree_00bd8b30 -> std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector>>, std::_Select1st<std::pair<unsigned long const, CArray<C3DVector>>>, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CArray<C3DVector>>>>, 0x00C1C030 CAudioDevice -> CAudioResources, 0x00C21E20 CLookupOwner_00c21e20 -> CSoundEventSet, 0x00C35CA0 CEngine -> _global.

**Tests.** 44 rows keep their old test (MODEL_TESTS.tsv: 8 change in names only, 36 have other classes round an unchanged function); 5 tests are changed.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 23, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00D6AEA0.
- Slot names against the homes: all 304 slots of the 7 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??_GCBufferChunk@CFileInstaller@@QAEPAXI@Z` (home 0x009C65C0) in 0x009C6D60
  - `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0) in 0x00CFD6C0, 0x00D6AEA0
- On trial objects before the build: 49 of 49 rows equal to Fable.exe, 0 other targets, 0 other strings (exe.py and retail.sh); the 18 thin rows are equal to Fable.exe too.
- The preprocessed text of the readers of the eight headers is that of HEAD.
- The names that the kit takes away stand in no landed object outside the kit (orphan_check.py).

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006F0810: 0x00B12EF0, 0x00BD8B30; 0x00726610: 0x00725B70; 0x00AF5090: 0x00AF56E0.
- 0x00725B70 `CTCPhysicsControlled::UpdateAdditionalImpulse` (not in the kit) calls 0x00726610 in Fable.exe (call at 0x00725C13), but its text builds the functor `CApplyAdditionalImpulseIfInCombatAndTooClose`, and a landed table line ties that call to 0x00727500. FableWin.pdb has `CApplyAdditionalPlayerImpulseIfTooClose` in tc_physics_controlled.obj, the name this kit gives. The kit does not change that row or that line; both need a correction.
- A test on the row's own object for each of the 36 rows named on top.
- 0x00AF56E0 with 0x00AF5090: one file text for particle_system.cpp.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 50.
- Behaviour tests (`logs/kit_tests.log`): 50 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 5 rows pass, 0 stop.
- Call targets (step 4c): C_ONE_14: 364 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ONE_14: 50 rows read, 36 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 50 row objects, 0 clashes; 29 new self names, 24 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ONE_14 renamed homes 29 call sites 93 groups to look at 17
- Local classes (`local_models.py`): 49 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 615 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C f050f0adf0 (`logs/land_check.log`, last line). Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop.
- **Selection change (step 7d).** 11 homes, 0x00726610, 0x00748AF0, 0x00828CD0, 0x009C6D60, 0x009C7150, 0x009C76D0, 0x00A46460, 0x00AA8F40, 0x00AF6ED0, 0x00BD8A10, 0x00BD8D00, go from strong to pick-any: 11 template functions and members of class templates (0x00726610, 0x00748AF0, 0x00828CD0, 0x009C6D60, 0x009C7150, 0x009C76D0, 0x00A46460, 0x00AA8F40, 0x00AF6ED0, 0x00BD8A10, 0x00BD8D00).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on f050f0adf0 (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: functions with several names or a stand-in name have one name each now (49 rows)
- Body: Names kit, 49 rows and 18 rows that only include one of them. Every address that the kit names is called by one name in all rows of the kit. The names come from the PDBs and from the GameCODA SDK; the STLport instances that no PDB has are named by their types, with a line in the table of descriptive names. Eight shared headers get text behind new switches that are off by default. No function changes a byte.
