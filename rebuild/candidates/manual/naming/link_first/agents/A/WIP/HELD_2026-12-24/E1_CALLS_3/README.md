# E1_CALLS_3: 84 rows call landed functions by their own names

Built at 1c76f0522a with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** The code of these rows calls a landed function by a name that the function does not have: an invented name, or the right function with other parameter or return types. A linker finds no such function, or a stand-in that is bound to it by hand.

**Change.** 84 rows of the research list RS6 (groups G005, G006 and G007) use the name of the landed function now. For each line the place in Fable.exe was read: the call goes to the address in the table, and that address is the landed row with the new name. The class is declared by its shared header where one exists.

**Shared headers.** Declarations only, each under its own new switch: `C2DVector.h`, `CDefClassBase.h`, `COpinionReactionManager.h`, `CSalOpenAL.h`, `CTCAnimationComplex.h`. Nothing else in them changes.

| | |
|---|---|
| rows | 84 |
| names corrected | 77 |
| rows that change their own name | 12 |

## Per line
| row | name in the code at HEAD | now | Fable.exe | basis |
|---|---|---|---|---|
| 0x008445A0 | `bool CThing::IsInRange(C3DVector const &, float)` | `bool CThingPhysical::IsInRange(C3DVector const &, float) const` | 0x006A4DF0 | only the used name is in a PDB name set; Fable.exe: 1 uses go to the row |
| 0x0096D380 | `bool CTCVillage::IsTimeBetween(void *, long)` | `bool CTCVillage::IsTimeBetween(std::vector<long, std::allocator<long>> const &, long) const` | 0x00658620 | only the used name is an STLport instance; Fable.exe: 1 uses go to the row |
| 0x00C42DD0 | `CEAXBuffer::CEAXBuffer(CEAXListener *, unsigned long, unsigned long, long, long *)` | `CEAXBuffer::CEAXBuffer(CEAXListener *, long, long, EAXVERSION, _CHANGES **)` | 0x00C61610 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C457E0 | `float CFractalSource_00c457e0::GetValue(void)` | `float CFloatPair::GetY(void) const` | 0x00C1BD50 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C465F0 | `float SRegionKey_00c465f0::Height(void) const` | `float C2DVector::GetLength(void) const` | 0x00C46E90 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C4E1B0 | `long CAudioSoundBuffer::Create(SWaveData const *)` | `long CAudioBuffer::Create(SAudioBufferDesc const *)` | 0x00C4DC40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C57460 | `bool CAudioContext::Initialize(bool)` | `bool CSalOpenAL::LoadDLL(bool)` | 0x00C565F0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C5D490 | `void AddFloat128BlockSSE2(float const *, long *)` | `void AccumulateFloatBlockSSE2(float const *, long *)` | 0x00C5D2E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C62500 | `CHandleTable_00c62500 * CHandleOwner_00c62500::GetHandleTable(SContext_00c62500 *)` | `CHandleTable * CAmbientTrigger::GetHandleTable(CAmbientSource *)` | 0x00C62440 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C62750 | `void CDecompressorInterface::Release(void)` | `void DestroyDecompressor(CDecompressor *)` | 0x00C73D90 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00C705B0 | `void Audio_RenderMultichannelData(SUnprovenImpulse52 const *, unsigned long, short *, unsigned long)` | `void BuildKernelRows4(short const *, long, short *, long)` | 0x00C78970 | the landed name stands; Fable.exe: 3 uses go to the row |
| 0x00C70F80 | `void Audio_RenderMultichannelData_Alt(SUnprovenImpulse52 const *, unsigned long, short *, unsigned long)` | `void BuildKernelRows8(short const *, long, short *, long)` | 0x00C7BA00 | the landed name stands; Fable.exe: 3 uses go to the row |
| 0x00CAF500 | `CBaseList::CBaseList(unsigned short const *)` | `CBaseList::CBaseList(unsigned short *)` | 0x00CB12E0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00CBB680 | `void std::list_T_00cbb680::clear(void)` | `void std::_List_base<CCountedPointer<CSpawnedFuncBase>, std::allocator<CCountedPointer<CSpawnedFuncBase>>>::clear(void)` | 0x00CBB090 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00CBBD40 | `void std::list_T_00cbbd40::clear(void)` | `void std::_List_base<CCountedPointer<CSpawnedFuncBase>, std::allocator<CCountedPointer<CSpawnedFuncBase>>>::clear(void)` | 0x00CBB090 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00CBC660 | `SPair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * CRetailVector<SPair<unsigned __int64, NScript::CRuntimeScriptedEntityP ...` | `std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * std::vector<std::pair<unsigned __int64, NScript::CRuntimeScriptedE ...` | 0x00CBBDA0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00CBE2E0 | `char CST_HelperCheck(CScriptThing *)` | `bool IsThingActive(CScriptThing const &)` | 0x00CBE1AA | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00CBF679 | `CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase(void)` | `CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase(void)` | 0x007E74D0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x01229B20 | `void AutoTinyThunkTarget::Invoke_006fd040(void)` | `CSymbolMap::~CSymbolMap(void)` | 0x006FD040 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0056FDC3 | `CWideString CTCInventoryBase::GetInventoryText(long)` | `CWideString NInventory::CTCInventoryBase::GetInventoryText(long) const` | 0x005BD273 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0056FE7C | `CWideString CTCInventoryBase::GetInventoryText(long)` | `CWideString NInventory::CTCInventoryBase::GetInventoryText(long) const` | 0x005BD273 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00658ACB | `bool CTCVillage::GetTimes(CLongVector const &, long, float &, float &) const` | `bool CTCVillage::GetTimes(std::vector<long, std::allocator<long>> const &, long, float &, float &) const` | 0x00658716 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00658C5B | `bool CTCVillage::GetTimes(CLongVector const &, long, float &, float &) const` | `bool CTCVillage::GetTimes(std::vector<long, std::allocator<long>> const &, long, float &, float &) const` | 0x00658716 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0069F9E0 | `void CTCCreatureModeManager::RestartCurrentMode(void)` | `void CTCCreatureModeManager::RefreshCurrentMode(void)` | 0x0073A840 | a PDB name set has this function (class and name) with this signature; the landed name is in none; Fable.exe: 1 uses go to the row |
| 0x006CBA80 | `void CTCCreatureNavigation::SetNavigatorToType(long)` | `void CTCCreatureNavigation::SetNavigatorToType(unsigned long)` | 0x006CBA80 | follows the renamed row |
| 0x006D83B0 | `void CTCCreatureModeManager::UpdateFrontMode(void)` | `void CTCCreatureModeManager::RefreshCurrentMode(void)` | 0x0073A840 | a PDB name set has this function (class and name) with this signature; the landed name is in none; Fable.exe: 2 uses go to the row |
| 0x0070C0D0 | `CMeshDataBank * CAnimateThing::GetMeshBank_2(void)` | `CMeshDataBank const & CAnimateThing::GetMeshBank(void) const` | 0x0070C0D0 | follows the renamed row |
| 0x0071FE70 | `void __adjust_heap(SMorphWeight *, int, int, SMorphWeight, CIsSkeletalMorphLowerPriorityThan)` | `void _Adjust_heap(SMorphWeight *, long, long, SMorphWeight, CIsSkeletalMorphLowerPriorityThan)` | 0x0071F650 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00732950 | `CAnimateThing * CTCAnimationComplex::GetAnimation(void)` | `CAnimateThing & CTCAnimationComplex::GetAnimation(void)` | 0x0070B460 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00732950 | `void CAnimateThing::UpdateFrameLogic(CAnimFrameUpdate const &)` | `void CAnimateThing::Update(CAnimateThingUpdate const &)` | 0x0070E8B0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00750470 | `void CAnimateThing::UpdateFrameLogic(CAnimFrameUpdate const &)` | `void CAnimateThing::Update(CAnimateThingUpdate const &)` | 0x0070E8B0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0075E270 | `void CTCCameraPointScriptedSpline::UpdateSplines(void)` | `void CTCCameraPointScriptedSpline::UpdateSplines(void)` | 0x0075DDF0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0075E3F0 | `void CTCCameraPointScriptedSpline::UpdateSplines(void)` | `void CTCCameraPointScriptedSpline::UpdateSplines(void)` | 0x0075DDF0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x007EE8F0 | `CCharString CTCChest::GetOpenAnimationForCreature(void) const` | `CCharString CTCChest::GetOpenAnimNameForCreature(void) const` | 0x00750240 | follows the renamed row |
| 0x00890A50 | `bool COpinionReactionManager_Retail::AttachOpinionSource(CThing_Retail *, long, CTCOpinionSource_Retail **)` | `bool COpinionReactionManager::AttachOpinionSource(CThing &, long, CTCOpinionSource **) const` | 0x00700820 | a PDB name set has this function (class and name) with this signature; the landed name is in none; Fable.exe: 1 uses go to the row |
| 0x00911F80 | `void CAIStateGroup_FlyingThingBase::ExecuteFlyingPath(C3DVector const &)` | `EAIActionReturn CAIStateGroup_FlyingThingBase::AIAction_RandomFlyToPos(C3DVector const &)` | 0x009130D0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00913EB0 | `void CAIStateGroup_FlyingThingBase::ExecuteFlyingPath(C3DVector const &)` | `EAIActionReturn CAIStateGroup_FlyingThingBase::AIAction_RandomFlyToPos(C3DVector const &)` | 0x009130D0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0095B020 | `void CTCCreatureNavigation::SetNavigatorToType(long)` | `void CTCCreatureNavigation::SetNavigatorToType(unsigned long)` | 0x006CBA80 | follows the renamed row |
| 0x0097EF60 | `bool CTCCreatureModeManager::HasMode(unsigned long)` | `bool CTCCreatureModeManager::IsModeActive(unsigned long) const` | 0x0073A8A0 | the landed name stands; Fable.exe: 4 uses go to the row |
| 0x0097F3A0 | `bool CTCCreatureModeManager::HasMode(unsigned long)` | `bool CTCCreatureModeManager::IsModeActive(unsigned long) const` | 0x0073A8A0 | the landed name stands; Fable.exe: 4 uses go to the row |
| 0x00C418C0 | `int CAudioObject::AttachConfiguredBackend(CUnprovenAudioSource *, unsigned int, CUnprovenAudioConfiguration24 const *, CUnprovenAudioConfiguration24 c ...` | `long CAudioObject::AttachConfiguredBackend(CSoundBuffer *, unsigned long, SVoiceCaps const *, SVoiceCaps const *, CVoice **)` | 0x00C43B30 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C448A0 | `int CAudioObject::AttachConfiguredBackend(CUnprovenAudioSource *, unsigned int, CUnprovenAudioConfiguration24 const *, CUnprovenAudioConfiguration24 c ...` | `long CAudioObject::AttachConfiguredBackend(CSoundBuffer *, unsigned long, SVoiceCaps const *, SVoiceCaps const *, CVoice **)` | 0x00C43B30 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70240 | `void ResampleStereoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, long, long)` | `void ResampleStereoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, short, short)` | 0x00C7AB20 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70240 | `void ResampleMonoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long, long)` | `void ResampleMonoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, short, short)` | 0x00C79440 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C702E0 | `void ResampleStereoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, long, long)` | `void ResampleStereoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, short, short)` | 0x00C7AB20 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C702E0 | `void ResampleMonoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, long, long)` | `void ResampleMonoRampMMX(short const *, unsigned long, unsigned long, unsigned long, long *, short, short)` | 0x00C79440 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70C10 | `void ResampleStereoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, long, long)` | `void ResampleStereoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, short, short)` | 0x00C843F0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70C10 | `void ResampleMonoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long, long)` | `void ResampleMonoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, short, short)` | 0x00C7E420 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70CB0 | `void ResampleStereoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, long, long)` | `void ResampleStereoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long *, unsigned short, short, short)` | 0x00C843F0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C70CB0 | `void ResampleMonoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, long, long)` | `void ResampleMonoRampFIR(short const *, unsigned long, unsigned long, unsigned long, long *, short, short)` | 0x00C7E420 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C72AF0 | `void CAudioSource::SetPitchProperties(float const *, __int64)` | `void CAudioSource::SetPitchProperties(SPitchProperties const *, __int64)` | 0x00C71F10 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C72E00 | `void CAudioSource::SetPitchProperties(float const *, __int64)` | `void CAudioSource::SetPitchProperties(SPitchProperties const *, __int64)` | 0x00C71F10 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00C72E00 | `void CAudioSource::ComputePitchScale(float const *, __int64)` | `void CAudioSource::ComputePitchScale(SPitchProperties const *, __int64)` | 0x00C71F80 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0122ADD0 | `void AutoTinyThunkTarget::Invoke_00c1c820(void)` | `PKCCriticalSection::~PKCCriticalSection(void)` | 0x00C1C820 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0122ADE0 | `void AutoTinyThunkTarget::Invoke_00c1c820(void)` | `PKCCriticalSection::~PKCCriticalSection(void)` | 0x00C1C820 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x0044A2A0 | `CPlayer * CPlayerManager::GetPlayer_00449910(long)` | `CPlayer const & CPlayerManager::GetPlayer(long) const` | 0x00449910 | the landed name stands; Fable.exe: 3 uses go to the row |
| 0x0047DBB8 | `NUISystem::CComponent ** CComponentVector::erase(NUISystem::CComponent **, NUISystem::CComponent **)` | `NUISystem::CComponent ** std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *>>::erase(NUISystem::CComponent **, NUISystem::CCo ...` | 0x00485AA7 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x004EAFC9 | `void CBaseDef::Copy(CDefClassBase const *)` | `CDefClassBase & CDefClassBase::operator=(CDefClassBase const &)` | 0x00431F10 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x005163B0 | `CThingList * CThingSearchTools::PeekTypeList(long) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekTypeList(long) const` | 0x0049C780 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x00516530 | `CThingList * CThingSearchTools::PeekTypeList(long) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekTypeList(long) const` | 0x0049C780 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x005166B0 | `CThingList * CThingSearchTools::PeekTypeList(long) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekTypeList(long) const` | 0x0049C780 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x0051B770 | `CMapInfo * std::__copy<CMapInfo *, CMapInfo *, int>(CMapInfo *, CMapInfo *, CMapInfo *, std::random_access_iterator_tag const &, int *)` | `CMapInfo * std::__copy<CMapInfo const *, CMapInfo *, int>(CMapInfo const *, CMapInfo const *, CMapInfo *, std::random_access_iterator_tag const &, int ...` | 0x005150E0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00580B2F | `std::_Rb_tree_node<std::pair<void *const, float>> * std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> ...` | `std::_Rb_tree_node<std::pair<unsigned long const, long>> * std::_Rb_tree<unsigned long, std::pair<unsigned long const, long>, std::_Select1st<std::pai ...` | 0x0057FED6 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x005BC505 | `long LookUpInventoryItemDef(long)` | `static EInventoryActionType CTCInventoryItem::GetUseButtonActionType(long)` | 0x005D9710 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x005BFF07 | `CTCBase::CTCBase(CThing *)` | `CTCBase::CTCBase(CThing &)` | 0x00686800 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x006437D0 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 | the landed name stands; Fable.exe: 6 uses go to the row |
| 0x00663510 | `CAnimationEntry * CThingCreatureBase::GetAnimFromName(CCharString const &, long)` | `CAnimationEntry const & CThingCreatureBase::GetAnimFromName(CCharString const &, long) const` | 0x00662A00 | the landed name stands; Fable.exe: 4 uses go to the row |
| 0x007026A0 | `CTCBase::CTCBase(CThing *)` | `CTCBase::CTCBase(CThing &)` | 0x00686800 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x007308F0 | `void CAnimateThing::UpdateFrameLogic(CAnimFrameTime const &)` | `void CAnimateThing::Update(CAnimateThingUpdate const &)` | 0x0070E8B0 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x0073DA50 | `std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> const * CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo, C ...` | `std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> * CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo, CKeyPai ...` | 0x0073D250 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x00749B40 | `void CAnimateThing::UpdateFrameLogic(CAnimFrameTime const &)` | `void CAnimateThing::Update(CAnimateThingUpdate const &)` | 0x0070E8B0 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x0074D940 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 | the landed name stands; Fable.exe: 6 uses go to the row |
| 0x007534B0 | `CTurnState * CTCTurnSource::GetState(void)` | `CAnimateThing const & CTCAnimationComplex::PeekAnimation(void) const` | 0x0070B470 | the landed name stands; Fable.exe: 3 uses go to the row |
| 0x00783020 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 | the landed name stands; Fable.exe: 6 uses go to the row |
| 0x00788555 | `void CAnimateThing::UpdateFrameLogic(CAnimFrameTime const &)` | `void CAnimateThing::Update(CAnimateThingUpdate const &)` | 0x0070E8B0 | the landed name stands; Fable.exe: 5 uses go to the row |
| 0x007E6EC0 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 | the landed name stands; Fable.exe: 6 uses go to the row |
| 0x008918C0 | `void CGameUI_Retail::ShowGuildMasterMessage(CCharString const &, long, bool)` | `void CPlayerGui::AddGuildSealMessage(CCharString const &, long, bool)` | 0x00437800 | the landed name stands; Fable.exe: 1 uses go to the row |

**Two copies cured.** 0x00788555 called its own copy of `bitset<274>::test`; it uses the shared switch that only declares it (home 0x00410DE0). 0x005BFF07 had a compiler-made destructor of CTCInventoryBase in its object; the class has its own (0x005C00A0), so the row declares it.

**Three empty destructors.** 0x00C4BF90, 0x00C61C90 and 0x00C62A20 are one `ret` each. Their callers destroy a CRACBuffer, a CPKVoiceHandle and a C16BitSamplePtr object there, so the rows take these names (class names as the landed callers have them).

**One unwind row more.** 0x01215560 is the unwind funclet of 0x00C465F0 and is compiled from the same file. Its text does not change; its object names `C2DVector::GetLength` now, so it is listed with the kit.

**Checks.** CHECKS

## Landing
- Queue subject: `land: 84 rows call landed functions by their own names (E1_CALLS_3)`
- Body: `Name-risk work, list RS6. The callers use the name that the called function has in the landed sources. No function byte changes.`
