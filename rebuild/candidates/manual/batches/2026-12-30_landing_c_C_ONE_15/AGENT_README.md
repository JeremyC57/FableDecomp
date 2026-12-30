# C_ONE_15: 81 addresses with several names or a stand-in keep one

Account C kit. 109 rows (and 2 thin rows whose text does not change: 0x00401620 includes 0x00402510, 0x0098DE90 includes 0x0098ABF0), 5 respelled tests, 7 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name.

**On top: open work and what needs reading**

- **OPEN WORK, 55 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"): 0x00412970 0x0041C7B0 0x0042D191 0x0043006F 0x004301C9 0x004406A0 0x00471865 0x0047197A 0x00471A4F 0x00499AA0 0x004AE300 0x004AE490 0x004AE6C0 0x004AE710 0x004AE760 0x004AE810 0x004DA3E7 0x004DBE1D 0x004DFB5E 0x00506940 0x00513BF0 0x005150E0 0x00515250 0x00519CD0 0x0051B560 0x0051F980 0x0051FA00 0x0052B300 0x005C0D9D 0x005F9E60 0x006186F0 0x00618790 0x00655A52 0x00661720 0x00665860 0x00668A80 0x006698D0 0x00685EE0 0x00687FD0 0x00689DF0 0x0068AE30 0x0068BC70 0x00691AE0 0x007461C0 0x0076D900 0x0098D9F0 0x009B05F0 0x009B0AC0 0x009B71B0 0x009B91F0 0x009D4CE0 0x009F7910 0x009F7940 0x009F7970 0x009F79A0. These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv).
- **Evidence by order, not proof by a caller: 0x004AE6C0, 0x004AE710 and 0x004AE760 are one body three times.** They differ only in the distance of their call to `_M_erase` 0x004AE490, and no call or jump in Fable.exe goes to any of them, so neither bytes nor callers say which is which. The order decides: VC7.1 writes a called function before its caller. The object of 0x004AE810 `checked_delete<CScriptConversationManager>` holds them in this order: the tree's destructor, the map's destructor, `~CScriptConversationManager` (its only member with a destructor is that map), and `checked_delete` last; Fable.exe has the three and then 0x004AE810 in the same order. FableWin.pdb has the manager's and the map's destructor as functions of their own (world.obj, 791 and 792; that debug build has the caller first). 0x004AE550 is `clear` of the same tree.
- **43 rows change in names or in one expression only** and keep the old test too (reason "names only"). Eleven rows have a test that links their object or their source; five of them are respelled with the names: 0x004189C2 0x00471832 0x00491AD2 0x0049E7C0 0x0049E8C0. The tests of 0x0076C810, 0x0076C8A0, 0x00435530, 0x0068B2E0, 0x0068B7C0 and 0x00691130 need no change.
- **Eight rows join so that a proven name does not stand against a wrong body.** `CInputProcessGameBase::GetMouseMovement` is 0x00687D20 (ordinary, input_process_game_base.cpp 172-174; it asks the player interface); 0x00689DF0 0x0068AE30 0x0068B2E0 0x0068B7C0 0x0068BC70 0x00691130 0x00691AE0 had an inline body of their own under that name. FableWin.exe has no such call there: the seven functions build the vector from the event's data, and so do the rows now. In the same way 0x00435530 `CDisplayEngine::DoRender` tests `DrawGame` itself; its inline `IsRenderingNormalScene` was not the function 0x00434D60 (display_engine.cpp 621-628).
- **0x00655A52 joins with 0x0043F750** (the deleting destructor of `CStatBar::CChangeText`): the row's own copy of it was built for size. The list is written as an explicit specialisation now, so that `erase` stays built for size and the copy has the bytes of its home.
- **`CMapInfo::operator=` 0x00513BF0 is the compiler's own** (both PDBs; on the MAY list of home_change.py). The row uses engine/CMapInfo.h now, so it is pick-any like the copies in 0x005150E0, 0x00519CD0 and 0x0051B560.
- **Five homes go from strong to pick-any** (HOME_CHANGE.tsv): 0x00513BF0 (above, written by the compiler), 0x0041C7B0 (`_List_iterator_base::_M_decr`, inline in STLport's _list.h, 118 landed copies), 0x004AE760 (`~CScriptConversationManager`, script_conversation_manager.hpp line 53 in FableWin.pdb) and two that are inline in animate_thing.hpp: 0x00661720 `CAnimateThing::IsInterruptable` (FableWin.pdb, animate_thing.hpp line 281) and 0x00668A80 `CAnimateThing::IsMainAnimFinished` (FableWin.pdb and Ego_d.pdb; six landed rows hold identical pick-any copies). The template instances and the deleting destructors become pick-any by their kind.
- **Two names of data stood the wrong way round:** 0x013B85F6 is `GSaveInputs` and was called `g_LoadEventPackages`, 0x013B85F5 is `GLoadInputs` and was called `g_SaveEventPackages`. Read in FableWin.exe, `CMainGameComponent::Run`, in the order of 0x004189C2; the three old names were descriptive, their lines go. 0x013B8628 is `GPresentImmidiate` (sic).
- **OPEN WORK, seven used copies differ from Fable.exe and are called** (as at HEAD: same bytes, same relocations; the kit does not make them and does not cure them). Row, home, bytes: 0x00435530 holds the deleting destructor of `CTBaseSingleton<CEngineManager>` 0x004360F0 (30) and `GetAllThingsInRoughArea<CThing, CThingFilter_OverlappingCircle>` 0x00436D60 (569); 0x00490A22 holds `IS_THING_ALIVE<const CThingPlayerCreature*>` 0x0043DBF0 (22); 0x0049A0B0 holds `vector<long>::push_back` 0x00485FF3 (50), `vector<CCharString>::erase` 0x0043336A (104) and `vector<CTexture>::_M_insert_overflow` 0x0049B480 (280); 0x00665860 holds the constructor of `CAnimInit` 0x005B33F4 (59).
- **90 copies in landed rows outside the kit differ from eight homes that get their names here** (DIFFCOPY_OK.txt): unused, bytes as at HEAD, each behind its home in link_order.txt. No behaviour test was run on them.
- **Copies without a home: 422 in 45 rows** (logs/COPY_NOHOME.tsv). Same bytes found in Fable.exe: 211 (no proof of the name); not found: 67; too short to search: 144.
- **Declarations without layout and casts:** 0x0043024E calls the shared tree's constructor through a cast on `this`, as at HEAD; 0x009B0AC0 reads its instance list as `**reinterpret_cast<unsigned long* const*>`, because `Instances[0]` leaves an `add eax,8` that Fable.exe does not have (12 other forms tried). The row uses the shared `CCharString` of fable_string.h now, whose `GetAsCharArray` gives `CCharString::NullChar` 0x0129AAF4 for a null string, as Fable.exe does; its own class gave "".
- **Scaffolding, not retail** (each line says so in the source): helpers in an unnamed namespace that make the compiler write an implicit function, among others in 0x0042D191; the address of the member in 0x0041C7B0, 0x00661720 and 0x00668A80.
- **0x009A0880 (`CCharString::SetString`) is not in this kit** (nor the rows that hold a copy of it: 0x0099EC70 0x0099F180 0x0099F7A0 0x009A08B0 0x005ACEDA): it needs a switch in fable_string.h.
- **Three more addresses wait**, each because one landed row stands against the name: 0x0051C110 (used copy in 0x00507070 differs), 0x0052B270 (0x008A89D0 defines it with another body; 24 forms tried; the row 0x0051F980 calls it by its PDB spelling already, as 0x00834530 does at HEAD, so the address has two spellings until its own row follows), 0x006A4DF0 with 0x008445A0 (0x00854DD0 holds its own body; 30 forms tried).

**New inline controls** (each one taken out once and measured on the row's object)

- 0x00471A4F: forceinline by FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE; without it `_M_clear` calls `_Destroy` instead of `__destroy_aux`.
- 0x00655A52: optimize "" below the specialised list; without it the used copy of the deleting destructor 0x0043F750 differs from its home.
- 0x00471865: forceinline by the shared switches FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE and FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE; without either the own function differs from Fable.exe.
- 0x004AE710: forceinline by FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR; without it the compiler writes no map destructor of its own.
- 0x00515250: noinline by FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL; without it the function is not written under its __fastcall name.
- 0x0051B560 and 0x00519CD0: noinline by FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE; without it `_M_range_insert` differs from Fable.exe (in 0x0051B560 the used copy of it).
- 0x009B71B0 and 0x009B05F0: out of line by FABLE_STLP_OUTOFLINE_UNINIT_COPY and _FILL_N (noinline); without either `_M_insert_overflow` differs from Fable.exe (in 0x009B05F0 the used copy of it).
- 0x0051FA00, 0x0052B300, 0x005C0D9D and 0x006186F0: FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE; without it the own function (0x0052B300, 0x006186F0), the used copy of `GetAllThings` (0x0051FA00) or an unused copy of `bitset::test` (0x005C0D9D) differs.
- 0x005F9E60: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE; without it the own function differs.
- 0x006698D0: forceinline by FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE; without it the own function differs.
- 0x009B0AC0: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE; without it the used copy of `_M_insert_overflow` differs from its home.
- 0x009B9490: FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE; without it the own function differs.
- 0x00506940 and 0x0098D9F0: optimize "s" round explicit specialisations of `clear` (home 0x0043027A) and the destructor (home 0x004302CD) of the tree of `CCharString` and `long`; without it the unused copy of `clear` differs from its home.
- 0x009D4CE0: optimize "s" round `clear` of the same tree; without it the unused copy differs from its home 0x0043027A.
- 0x0076C8A0: optimize "s" round the constructor of `_List_base<CIntelligentPointer<const CThing>>` (home 0x00655AD8, built for size); the constructor of the row expands it as before.

## 1. What changes

111 rows. 48 functions take another name; the others keep theirs and only call by better names. Shared headers: 7 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ONE_15.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00412970 | `void CRetailVector_00412970::push_back(SInputRecord_00412970 const &)` | `void std::vector<CDateAndTime>::push_back(CDateAndTime const &)` | descriptive: best-evidence:header-template-instance |
| 0x0041C7B0 | `void Iter::Step(void)` | `void std::_List_iterator_base::_M_decr(void)` | descriptive: best-evidence |
| 0x0042D191 | `S * S::M(void *)` | `std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>> & std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>>::operator=(std::map<uns...` | FableWin.pdb, Ego_d.pdb |
| 0x0043006F | `void ** Stack_Initialize(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<unsigned long const, unsigned long>>::_Rb_tree_base<std::pair<unsigned long const, unsigned long>>(std::allocator<std::pair<unsigned long ...` | descriptive: best-evidence:header-template-instance |
| 0x004301C9 | `ListNodeOwner_004301c9 * ListNodeOwner_004301c9::ListNode_Construct(unsigned long, unsi...` | `std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long>>, std::less<unsigned long>>::...` | descriptive: best-evidence:header-template-instance |
| 0x00434D60 | `bool CDisplayEngine_Methods::IsScreenFadeInactive(void) const` | `bool CDisplayEngine::IsRenderingNormalScene(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0043F750 | `void * CRecordWithWideStringAt10::`scalar deleting dtor'(unsigned int)` | `void * NPlayerGui::CStatBar::CChangeText::`scalar deleting dtor'(unsigned int)` | descriptive: one-source:caller-binding |
| 0x004406A0 | `std::list_T_004406a0::~list_T_004406a0(void)` | `std::list<CIntelligentPointer<CThing const>>::~list<CIntelligentPointer<CThing const>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x004458F0 | `C2DVector CGamePlayerInterface_Methods::GetMouseMovement(CInputEventCalls *)` | `C2DVector CGamePlayerInterface::GetMouseMovement(CInputEvent const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00471865 | `CAnimationVector & CAnimationVector::operator=(CAnimationVector const &)` | `std::vector<std::pair<unsigned long, CAnimationEntry>> & std::vector<std::pair<unsigned long, CAnimationEntry>>::operator=(std::vector<std::pair<unsigned long, CAnimat...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0047197A | `std::pair<unsigned long, CAnimationEntry> * std::vector<std::pair<unsigned long, CAnima...` | `std::pair<unsigned long, CAnimationEntry> * std::vector<std::pair<unsigned long, CAnimationEntry>>::_M_allocate_and_copy<std::pair<unsigned long, CAnimationEntry> cons...` | descriptive: best-evidence:header-template-instance |
| 0x004719CE | `std::pair<unsigned long, CAnimationEntry> * std::__copy_ptrs<std::pair<unsigned long, C...` | `std::pair<unsigned long, CAnimationEntry> * std::__copy_ptrs<std::pair<unsigned long, CAnimationEntry> const *, std::pair<unsigned long, CAnimationEntry> *>(std::pair<...` | descriptive: one-source:caller-binding |
| 0x00471A4F | `void DestroyElements_00471a4f(AutoTinyActiveFile *)` | `void std::vector<std::pair<unsigned long, CAnimationEntry>>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x004AE300 | `@ScalarDeletingDestructor_004ae300@12` | `void * std::pair<long const, CScriptConversation>::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x004AE490 | `void CTreeOwner_004ae490::FreeTree_CTreeOwner_004ae490(SNode *)` | `void std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>>::_M_erase(std::_Rb_t...` | descriptive: best-evidence:header-template-instance |
| 0x004AE550 | `void clear_004ae550(CTCCarryable *)` | `void std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x004AE6C0 | `CRetailTree_erase004ae490::~CRetailTree_erase004ae490(void)` | `std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>>::~_Rb_tree<long, std::pai...` | descriptive: best-evidence:header-template-instance |
| 0x004AE710 | `CRetailTree_erase004ae490::~CRetailTree_erase004ae490(void)` | `std::map<long, CScriptConversation, std::less<long>>::~map<long, CScriptConversation, std::less<long>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x004AE760 | `CRetailTree_erase004ae490::~CRetailTree_erase004ae490(void)` | `CScriptConversationManager::~CScriptConversationManager(void)` | FableWin.pdb, Ego_d.pdb |
| 0x004D78ED | `CCountedPointer<CUnprovenPointee_004d78ed>::~CCountedPointer<CUnprovenPointee_004d78ed>...` | `CCountedPointer<NEntityEvents::CEventBase>::~CCountedPointer<NEntityEvents::CEventBase>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x004DA3E7 | `void List::clear_004da3e7(void)` | `void std::_List_base<CAnimInit>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x004DBE1D | `void * ScalarDeletingDestructor_004dbe1d(void *, int, unsigned int)` | `void * CCountedPointer<NEntityEvents::CEventBase>::`scalar deleting dtor'(unsigned int)` | descriptive: best-evidence:header-template-instance |
| 0x004DFB5E | `void CRetailList_CValue_004d78ed::clear(void)` | `void std::_List_base<CCountedPointer<NEntityEvents::CEventBase>>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00515020 | `CMapInfo * std::vector<CMapInfo>::_M_allocate_and_copy<CMapInfo *>(unsigned int, CMapIn...` | `CMapInfo * std::vector<CMapInfo>::_M_allocate_and_copy<CMapInfo *>(unsigned int, CMapInfo *, CMapInfo *)` | descriptive: best-evidence:header-template-instance |
| 0x005150E0 | `CMapInfo * std::__copy<CMapInfo const *, CMapInfo *, int>(CMapInfo const *, CMapInfo co...` | `CMapInfo * std::__copy<CMapInfo *, CMapInfo *, int>(CMapInfo *, CMapInfo *, CMapInfo *, std::random_access_iterator_tag const &, int *)` | descriptive: best-evidence:header-template-instance |
| 0x00515250 | `void _Destroy_range_CMapInfo(CMapInfo *, CMapInfo *, SAllocator)` | `void std::__destroy_aux<CMapInfo *>(CMapInfo *, CMapInfo *, std::__false_type const &)` | descriptive: best-evidence:header-template-instance |
| 0x005190B0 | `CMapInfo * std::copy<CMapInfo const *, CMapInfo *>(CMapInfo const *, CMapInfo const *, ...` | `CMapInfo * std::copy<CMapInfo *, CMapInfo *>(CMapInfo *, CMapInfo *, CMapInfo *)` | descriptive: one-source:caller-binding |
| 0x00519800 | `void std::vector<CMapInfo>::reserve(unsigned int)` | `void std::vector<CMapInfo>::reserve(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00519CD0 | `void std::vector<CMapInfo>::_M_range_insert<CMapInfo const *>(CMapInfo *, CMapInfo cons...` | `void std::vector<CMapInfo>::_M_range_insert<CMapInfo *>(CMapInfo *, CMapInfo *, CMapInfo *, std::forward_iterator_tag const &)` | descriptive: one-source:caller-binding |
| 0x0051F980 | `void CThingManager::SetSuspendAllAI(CThingManager &, std::vector<CGenericVar> const &)` | `void CThingManager::SetSuspendAllAI(CThingManager &, std::vector<CGenericVar> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0051FA00 | `void CThingManager::SetAllBossesToBossPhase(CThingManager &, std::vector<CGenericVar> c...` | `void CThingManager::SetAllBossesToBossPhase(CThingManager &, std::vector<CGenericVar> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0052B300 | `void CThingSearchToolsMethods::GetAllThings<CThingAICreature, CResultVector<CThingAICre...` | `void CThingSearchTools::GetAllThings<CThingAICreature, std::vector<CThingAICreature *>, CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC>>(CFilter_Bind2<CThingFilte...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005C0D9D | `bool CThingSearchToolsMethods::GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(C...` | `bool CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(CThingFilter_HasTC const &, CThingBuilding **) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005F9C88 | `SResult CForwarder_005f9c88::Forward_CForwarder_005f9c88(SHandle, void *)` | `std::_Rb_tree_iterator<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<CTCInventoryAbilities::EUISpe...` | descriptive: best-evidence:header-template-instance |
| 0x006186F0 | `void CThingSearchToolsMethods::GetAllLeafThings<CThingAICreature, std::vector<CThingAIC...` | `void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::vector<CThingAICreature *>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>>(CFilter_Bind2<CThing...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00618790 | `void CThingSearchToolsMethods::GetAllLeafThings<CThingAICreature, std::vector<CThingAIC...` | `void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::vector<CThingAICreature *>, CFilter_Bind2<CThingFilter_EnemyCreature, CThingFilter_InMap>>(CFilter_Bind...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00661720 | `bool CAnimateThing::IsFinished(void) const` | `bool CAnimateThing::IsInterruptable(void) const` | FableWin.pdb, Ego_d.pdb |
| 0x00668A80 | `bool CAnimSet::IsFinished(void) const` | `bool CAnimateThing::IsMainAnimFinished(void) const` | FableWin.pdb, Ego_d.pdb |
| 0x006698D0 | `bool CThingSearchToolsMethods::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_Overlappin...` | `bool CThingSearchTools::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_OverlappingSphere, CThingFilter_PosInContainmentVolume>, CThingBuilding>(CFilter_Bind2<CThingFilt...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00685EE0 | `bool CThingSearchToolsMethods::GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, C...` | `bool CThingSearchTools::GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, CThingAICreature>(CThingFilter_AICreatureHasProperty const &, CThingAICreature **) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00687D20 | `void * GFPredicateAnd_and_predicate(Self *, int, void *, void *)` | `C2DVector CInputProcessGameBase::GetMouseMovement(CInputEvent const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007461C0 | `bool CThingSearchToolsMethods::GetPBestLeafThing<CFilter_Bind2<CThingFilter_NoiseCameFr...` | `bool CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<CThingFilter_NoiseCameFromThing, CThingFilter_NoiseCanBeHeardFromPosition>, CThingCompare_GetMostRecentlyCreate...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0076D900 | `void * CTCEnemy_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCEnemy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0098D9F0 | `CNamedShaderTable::~CNamedShaderTable(void)` | `CIndexedArray<CCharString>::~CIndexedArray<CCharString>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x009B71B0 | `void std::vector<std::pair<CCharString, unsigned long>>::_M_insert_overflow(std::pair<C...` | `void std::vector<std::pair<CCharString, unsigned long>>::_M_insert_overflow(std::pair<CCharString, unsigned long> *, std::pair<CCharString, unsigned long> const &, std...` | descriptive: best-evidence:header-template-instance |
| 0x009B91F0 | `void FinalInsertionSort_SElement24_009b91f0(SElement24 *, SElement24 *, SCompare)` | `void std::__final_insertion_sort<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo>>(...` | descriptive: best-evidence:header-template-instance |
| 0x009B9490 | `void Sort_SElement24_009b9490(SElement24 *, SElement24 *, SCompare)` | `void std::sort<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo>>(std::pair<unsigned...` | descriptive: best-evidence:header-template-instance |
| 0x009E9900 | `std::back_insert_iterator<std::vector<unsigned char>> std::__copy<unsigned char const *...` | `std::back_insert_iterator<CArray<unsigned char>> std::__copy<unsigned char const *, std::back_insert_iterator<CArray<unsigned char>>, int>(unsigned char const *, unsig...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004125A0 | `void std::vector<CDateAndTime>::_M_insert_overflow(CDateAndTime *, CDateAndTime const &, std::__false_type const &, u...` | 0x00412970 |
| 0x00413520 | `void CCountedPointer<CConsole>::Reset(CConsole *)` | 0x00687FD0 |
| 0x0041C780 | `std::_List_iterator_base::_List_iterator_base(std::_List_node_base *)` | 0x009F7910, 0x009F7940, 0x009F7970, 0x009F79A0, 0x009F7C20 |
| 0x0042CE7A | `std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned ...` | 0x0042D191 |
| 0x0043020A | `void std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long...` | 0x00506940, 0x0098D9F0, 0x009D4CE0 |
| 0x00436FB0 | `CEngineManager & CTBaseSingleton<CEngineManager>::Get(void)` | 0x004FEEC0, 0x005022F0, 0x00506940, 0x00506F30 |
| 0x00485B6C | `void std::vector<unsigned char>::_M_insert_overflow(unsigned char *, unsigned char const &, std::__true_type const &,...` | 0x009E9900 |
| 0x0049C770 | `std::list<CClass *> const & CThingSearchTools::PeekClassList(void) const` | 0x006CD3B0, 0x00914B20, 0x0093F8A0 |
| 0x0049C780 | `std::list<CClass *> const & CThingSearchTools::PeekTypeList(long) const` | 0x005C0D9D, 0x006186F0, 0x00618790, 0x006698D0, 0x00685EE0, 0x007461C0 |
| 0x004AE0E0 | `CScriptConversation::~CScriptConversation(void)` | 0x004AE300, 0x004AE490 |
| 0x00513830 | `CMapInfo * std::__uninitialized_copy<CMapInfo *, CMapInfo *>(CMapInfo *, CMapInfo *, CMapInfo *, std::__false_type co...` | 0x00519CD0 |
| 0x00514160 | `std::vector<long>::vector<long>(std::vector<long> const &)` | 0x00F38410 |
| 0x00515CC0 | `void std::vector<CThingAICreature *>::_M_insert_overflow(CThingAICreature **, CThingAICreature *const &, std::__true_...` | 0x0052B300, 0x006186F0, 0x00618790 |
| 0x0052B270 | `void CThingSearchTools::GetAllThings<CThingAICreature, std::vector<CThingAICreature *>, CThingFilter_None>(CThingFilt...` | 0x0051F980 |
| 0x00535470 | `std::vector<unsigned long>::vector<unsigned long>(std::vector<unsigned long> const &)` | 0x009B0AC0 |
| 0x005F8992 | `std::_Rb_tree_node<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>> * std::_Rb_tree...` | 0x005F9E60 |
| 0x005F9714 | `std::_Rb_tree_iterator<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>, std::_Nonco...` | 0x005F9C88 |
| 0x0068A01D | `$notRedefined$4416` | 0x00689DF0 |
| 0x00999C50 | `bool CAFile::StartFileScan(CWideString const &, CAFile::CFileScanInfo &, CWideString &)` | 0x009AEF60, 0x009AF480, 0x009B05F0 |
| 0x00999CB0 | `bool CAFile::ScanNextFile(CWideString const &, CAFile::CFileScanInfo &, CWideString &)` | 0x009AEF60, 0x009AF480, 0x009B05F0 |
| 0x009B80C0 | `void std::__unguarded_insertion_sort_aux<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, std::pair<uns...` | 0x009B91F0 |
| 0x009B8440 | `void std::sort<CWideString *>(CWideString *, CWideString *)` | 0x009AEF60, 0x009AF480 |
| 0x009B8EF0 | `void std::sort<std::pair<CCharString, unsigned long> *, CKeyPairCompareLess<CCharString, unsigned long>>(std::pair<CC...` | 0x009B05F0 |
| 0x009B8F70 | `void std::__insertion_sort<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, CKeyPairCompareLess<unsigne...` | 0x009B91F0 |
| 0x009B9170 | `void std::vector<std::pair<unsigned long, CDefinitionManager::CDefClassInfo>>::push_back(std::pair<unsigned long, CDe...` | 0x009B0AC0 |
| 0x009B9320 | `void std::__introsort_loop<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, std::pair<unsigned long, CD...` | 0x009B9490 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x009B0AC0 |
| 0x0138E189 | `bool CDefinitionManager::CreateChecksums` | 0x00402510, 0x009B05F0, 0x009B0AC0 |
| 0x013B85F5 | `bool GLoadInputs` | 0x004189C2 |
| 0x013B85F6 | `bool GSaveInputs` | 0x004189C2 |
| 0x013B861B | `bool GLeftAlignText` | 0x00402510, 0x00491AD2 |
| 0x013B8628 | `bool GPresentImmidiate` | 0x00402510, 0x004189C2 |
| 0x013B8648 | `bool GOnlyBuildStaticMaps` | 0x00402510, 0x004138D0, 0x00416953, 0x00499AA0 |
| 0x013B89C1 | `bool GDisplaySavingGameState` | 0x00498490, 0x00499AA0, 0x00499D90, 0x0049A0B0, 0x0049E7C0, 0x0049E8C0, 0x00687FD0 |
| 0x013CAA40 | `CCountedPointer<CConsole> CTBaseSingleton<CConsole>::PClass` | 0x00687FD0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00412970 CRetailVector_00412970 -> std::vector<CDateAndTime, std::allocator<CDateAndTime>>, 0x0041C7B0 _List_const_iterator<std::_List_val<CVsyncCallbackTimer::CPendingQuery -> std::_List_iterator_base, 0x0042D191 NScript -> std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState>>>, 0x0043006F _global -> std::_Rb_tree_base<std::pair<unsigned long const, unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long>>>, 0x004301C9 _global -> std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long>>, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long>>>, 0x0043F750 _global -> NPlayerGui::CStatBar::CChangeText, 0x004406A0 std -> std::list<CIntelligentPointer<CThing const>, std::allocator<CIntelligentPointer<CThing const>>>, 0x00471865 std -> std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry>>>, 0x0047197A std::vector<pair<unsigned long, CAnimationEntry> > -> std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry>>>, 0x00471A4F std::vector<std::pair<unsigned long, CAnimationEntry> > -> std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry>>>, 0x004AE300 _global -> std::pair<long const, CScriptConversation>, 0x004AE490 _unattributed -> std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>, std::allocator<std::pair<long const, CScriptConversation>>>, 0x004AE550 _global -> std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>, std::allocator<std::pair<long const, CScriptConversation>>>, 0x004AE6C0 CRetailTree_erase004ae490 -> std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>, std::allocator<std::pair<long const, CScriptConversation>>>, 0x004AE710 CRetailTree_erase004ae490 -> std::map<long, CScriptConversation, std::less<long>, std::allocator<std::pair<long const, CScriptConversation>>>, 0x004AE760 CRetailTree_erase004ae490 -> CScriptConversationManager, 0x004D78ED _global -> CCountedPointer<NEntityEvents::CEventBase>, 0x004DA3E7 _global -> std::_List_base<CAnimInit, std::allocator<CAnimInit>>, 0x004DBE1D _global -> CCountedPointer<NEntityEvents::CEventBase>, 0x004DFB5E CRetailList_CValue_004d78ed -> std::_List_base<CCountedPointer<NEntityEvents::CEventBase>, std::allocator<CCountedPointer<NEntityEvents::CEventBase>>>, 0x00515020 std::vector<CMapInfo> -> std::vector<CMapInfo, std::allocator<CMapInfo>>, 0x005150E0 _global -> std, 0x00515250 _global -> std, 0x00519800 vector<CMapInfo> -> std::vector<CMapInfo, std::allocator<CMapInfo>>, 0x00519CD0 std::vector<CMapInfo> -> std::vector<CMapInfo, std::allocator<CMapInfo>>, 0x005F9C88 _unattributed -> std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent *, std::less<CTCInventoryAbilities::EUISpellCategory>, std::allocator<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>>>, 0x00668A80 CAnimSet -> CAnimateThing, 0x00687D20 GFPredicateAnd<NScript::CPredicate_And<NScript::CPredicate_And<NScript::CPredicate_And<NScript::CIsThingAlive,NScript::CIsThingAlive>,NScript::CIsThingAlive>,NScript::CIsThingAlive>,NScript -> CInputProcessGameBase, 0x0098D9F0 CNamedShaderTable -> CIndexedArray<CCharString>, 0x009B71B0 std::vector -> std::vector<std::pair<CCharString, unsigned long>, std::allocator<std::pair<CCharString, unsigned long>>>, 0x009B91F0 _global -> std.

**Tests.** 98 rows keep their old test (MODEL_TESTS.tsv: 43 change in names only, 55 have other classes round an unchanged function); 5 tests link their object or include their source and are respelled.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 39, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 270 slots of the 13 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00435530: `??_G?$CTBaseSingleton@VCEngineManager@@@@UAEPAXI@Z` (home 0x004360F0, 30 bytes)
  - 0x00435530: `??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_OverlappingCircle@@@CThingSearchTools@@QBEX` (home 0x00436D60, 569 bytes)
  - 0x00490A22: `??$IS_THING_ALIVE@PBVCThingPlayerCreature@@@@YI_NABQBVCThingPlayerCreature@@@Z` (home 0x0043DBF0, 22 bytes)
  - 0x0049A0B0: `?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z` (home 0x00485FF3, 50 bytes)
  - 0x0049A0B0: `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` (home 0x0043336A, 104 bytes)
  - 0x0049A0B0: `?_M_insert_overflow@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@IAEXPAVCTexture@@ABV3@ABU__false_type@2@I_N@Z` (home 0x0049B480, 280 bytes)
  - 0x00665860: `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` (home 0x005B33F4, 59 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` (home 0x00434740) in 0x00435530
  - `??1?$_List_base@PAVCIEngine@@V?$allocator@PAVCIEngine@@@std@@@std@@QAE@XZ` (home 0x00436900) in 0x00435530
  - `??4?$pair@KVCAnimationEntry@@@std@@QAEAAU01@ABU01@@Z` (home 0x005E0E20) in 0x004719CE
  - `?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` (home 0x00485FE8) in 0x0049A0B0
  - `?IsIncludedInThingScans@CThing@@QBE_NXZ` (home 0x0048BC40) in 0x006CD3B0, 0x00914B20, 0x0093F8A0
  - `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` (home 0x005B33F4) in 0x008D6AC0, 0x008EA9F0
- On trial objects before the build: 111 of 111 rows equal to Fable.exe, 0 other targets, 0 other strings (exe.py and retail.sh).
- The preprocessed text of 3,931 readers of the seven headers is that of HEAD.
- The names that the kit takes away stand in no landed object outside the kit (orphan_check.py).
- The old number of the `goto` label `notRedefined` in 0x00689DF0 (4401) goes out of reloc_bindings.tsv: HEAD's own object writes 4419, the new one 4416.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x0052B270.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0049C770: 0x0052B270; 0x00514160: 0x0051C110; 0x00515CC0: 0x0052B270.
- A test on the row's own object for each of the 55 rows named on top.
- 0x009A0880 with its switch in fable_string.h; 0x0051C110, 0x0052B270, 0x006A4DF0.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 111.
- Behaviour tests (`logs/kit_tests.log`): 111 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 13 rows pass, 0 stop.
- Call targets (step 4c): C_ONE_15: 2684 references, 0 BAD, 0 BAD VALUE, 11 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ONE_15: 111 rows read, 229 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 111 row objects, 0 clashes; 69 new self names, 265 identical pick-any copies elsewhere, 90 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 2.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ONE_15 renamed homes 67 call sites 125 groups to look at 4
- Local classes (`local_models.py`): 109 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1760 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C 690461d75e (`logs/land_check.log`, last line); step 6b lists the 90 unused outside copies of DIFFCOPY_OK.txt. Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop.
- **Selection change (step 7d).** 27 homes, 0x00412970, 0x0041C7B0, 0x0042D191, 0x0043006F, 0x004301C9, 0x004406A0, 0x00471865, 0x00471A4F, 0x004AE300, 0x004AE490, 0x004AE550, 0x004AE6C0, 0x004AE710, 0x004AE760, 0x004DA3E7, 0x004DBE1D, 0x004DFB5E, 0x00513BF0, 0x00515250, 0x0051B560, 0x005F9C88, 0x00661720, 0x00668A80, 0x0076D900, 0x0098D9F0, 0x009B91F0, 0x009B9490, go from strong to pick-any: 3 deleting destructors, 19 template functions and members of class templates (0x00412970, 0x0042D191, 0x0043006F, 0x004301C9, 0x004406A0, 0x00471865, 0x00471A4F, 0x004AE490, 0x004AE550, 0x004AE6C0, 0x004AE710, 0x004DA3E7, 0x004DFB5E, 0x00515250, 0x0051B560, 0x005F9C88, 0x0098D9F0, 0x009B91F0, 0x009B9490), 5 with the reason in HOME_CHANGE.tsv (0x0041C7B0, 0x004AE760, 0x00513BF0, 0x00661720, 0x00668A80).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on 690461d75e (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: functions and data with several names or a stand-in name have one name each now (109 rows)
- Body: Names kit, 109 rows and 2 thin rows that include one of them. Every address that the kit names is called by one name in all rows of the kit. The names come from the PDBs; the STLport instances that no PDB has are named by their types, with a line in the table of descriptive names. Seven shared headers get declarations behind new switches that are off by default. No function changes its own bytes.
