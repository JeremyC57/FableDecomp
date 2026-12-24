# C_R3PLAIN_1: rows that take the names of the PDBs and of STLport, and call by them

Account C link-first kit from the name survey of the landed rows (reader R3, lists 3). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

78 rows. 41 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0040FCA0 | `void GFSerialiseVectorBinaryOut<CActionInputControl>(CDataOutputStream &, CRetailVector...` | `void GFSerialiseVectorBinaryOut<CActionInputControl>(CDataOutputStream &, std::vector<CActionInputControl> &)` | Ego_r.pdb, FableWin.pdb |
| 0x00412A50 | `void std::vector<ENavigatorType>::resize(unsigned int, ENavigatorType)` | `void std::vector<ETutorialCategory>::resize(unsigned int, ETutorialCategory const &)` | descriptive: one-source:caller-binding |
| 0x00412AA0 | `void std::vector<CActionInputControl>::resize(unsigned int)` | `void std::vector<CActionInputControl>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb |
| 0x00412C70 | `void GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStreamReader &, CRe...` | `void GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStream &, std::vector<CActionInputControl> &)` | Ego_r.pdb, FableWin.pdb |
| 0x0042B52B | `std::_Rb_tree_node<std::pair<CCharString const, CUnprovenValue_0042b52b>> * std::_Rb_tr...` | `std::_Rb_tree_node<std::pair<CCharString const, CCountedPointer<NUISystem::CComponent>>> * std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<NUIS...` | descriptive: one-source:caller-binding |
| 0x0043318D | `void CPersistContext::TransferVectorBinary<CActionInputControl>(std::vector<CActionInpu...` | `void CPersistContext::TransferVectorBinary<CActionInputControl>(std::vector<CActionInputControl> &)` | descriptive: best-evidence:CPersistContext::Transfer<T> one-argument body |
| 0x0043E0A0 | `_ForwardCall_0043e0a0` | `CIntelligentPointer<CThing>::~CIntelligentPointer<CThing>(void)` | FableWin.pdb |
| 0x00440C00 | `void std::__destroy_aux<std::_Deque_iterator<std::pair<CCharString, long>>>(std::_Deque...` | `void std::__destroy_aux<std::_Deque_iterator<std::pair<CCharString, long>, std::_Nonconst_traits<std::pair<CCharString, long>>>>(std::_Deque_iterator<std::pair<CCharSt...` | descriptive: one-source:caller-binding |
| 0x00450BBA | `CIVPointerRecord::~CIVPointerRecord(void)` | `CAnimationEntry::~CAnimationEntry(void)` | Ego_r.pdb, FableWin.pdb |
| 0x004530BB | `void CGuildMasterDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `void CGuildMasterDef::Transfer(CPersistContext &)` | Ego_r.pdb, FableWin.pdb |
| 0x004568BC | `void CEngineLightingManager_UpdateShadowScene(CEngineLightingManager *, void *, SVec2 *)` | `void CPersistContext::Transfer<C2DVector>(C2DVector &)` | descriptive: one-source:caller-binding |
| 0x00462F50 | `_AllocateType_char_462f50@12` | `bool * std::vector<bool>::_M_allocate_and_copy<bool const *>(unsigned int, bool const *, bool const *)` | descriptive: one-source:caller-binding |
| 0x00471954 | `CAnimationEntryData * CAnimationEntry(CAnimationEntryData *, void *, CAnimationEntryDat...` | `CAnimationEntry::CAnimationEntry(CAnimationEntry const &)` | Ego_r.pdb, FableWin.pdb |
| 0x00471F97 | `std::vector<EOpinionAttitudeType>::vector<EOpinionAttitudeType>(std::vector<EOpinionAtt...` | `std::vector<EOpinionAttitudeType>::vector<EOpinionAttitudeType>(std::vector<EOpinionAttitudeType> const &)` | FableWin.pdb |
| 0x00472033 | `_ForwardCall_00472033` | `std::vector<EOpinionAttitudeType>::~vector<EOpinionAttitudeType>(void)` | FableWin.pdb |
| 0x0047232B | `void _Fill_n(unsigned long *, unsigned int, unsigned long const &)` | `EOpinionAttitudeType * std::uninitialized_fill_n<EOpinionAttitudeType *, unsigned int, EOpinionAttitudeType>(EOpinionAttitudeType *, unsigned int, EOpinionAttitudeType...` | descriptive: one-source:caller-binding |
| 0x00497160 | `void _Adjust_heap(CWideString *, long, long, CWideString, NGameComponentHelpers::CCaseI...` | `void std::__adjust_heap<CWideString *, int, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString *, int, int, CWideString, NGameComponentHelp...` | descriptive: one-source:caller-binding |
| 0x0049B7F0 | `void std::vector<CTexture>::resize(unsigned int)` | `void std::vector<CTexture>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb |
| 0x004AA270 | `void CPersistTraits<ESaveType>::TransferBinaryIn(CMemoryDataInputStream &, ESaveType &)` | `void CPersistTraits<CWorld::ESaveType>::TransferBinaryIn(CMemoryDataInputStream &, CWorld::ESaveType &)` | FableWin.pdb |
| 0x004AB8B0 | `CMessageEvent * CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfTyp...` | `CMessageEvent const * CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(CMessageEventFilter_IsOfType const &) const` | Ego_r.pdb, FableWin.pdb |
| 0x004AE0E0 | `SHandleAndTextLists::~SHandleAndTextLists(void)` | `CScriptConversation::~CScriptConversation(void)` | FableWin.pdb |
| 0x004AE7B0 | `void * CRetailTree_004ae7b0::`scalar deleting dtor'(unsigned int)` | `void * std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptConversation>>, std::less<long>>::`scalar deleting ...` | descriptive: one-source:callee-tree |
| 0x004B85D0 | `void TransferBinaryIn_004b85d0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<int>::TransferBinaryIn(CMemoryDataInputStream &, int &)` | FableWin.pdb |
| 0x004C2B90 | `void __unguarded_insertion_sort_aux(CMeshInfo *, CMeshInfo *, CMeshInfo *, CSortPrimary...` | `void std::__unguarded_insertion_sort_aux<NGraphicAppearance::CMeshInfo *, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst>(NGraphicAppearance::CMeshInfo *, NGra...` | descriptive: one-source:callee-tree |
| 0x004D4458 | `CTCGraphicAppearanceStaticMeshFadeOutOnProximity * CTCGraphicAppearanceStaticMeshFadeOu...` | `CTCBase * NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::Alloc(CThing &)` | Ego_r.pdb, FableWin.pdb |
| 0x004D6209 | `N_007e3020::CTCCameraCollision * CTCCameraCollision_Alloc(CThing *)` | `CTCBase * CTCCameraCollision::Alloc(CThing &)` | Ego_r.pdb, FableWin.pdb |
| 0x004DFC42 | `pair<CCharString, CCharString> const & __median(pair<CCharString, CCharString> const &,...` | `std::pair<CCharString, CTCBase::CRegisteredTCInfo> const & std::__median<std::pair<CCharString, CTCBase::CRegisteredTCInfo>, CKeyPairCompareLess<CCharString, CTCBase::...` | descriptive: one-source:caller-binding |
| 0x004E189C | `CBase_00431f10_Derived_004e189c & CBase_00431f10_Derived_004e189c::operator=(CBase_0043...` | `CTCVolumeContainmentTrackerDef & CTCVolumeContainmentTrackerDef::operator=(CTCVolumeContainmentTrackerDef const &)` | Ego_r.pdb, FableWin.pdb |
| 0x004E823B | `void std::__introsort_loop(std::pair<CCharString, std::CRegisteredTCInfo> *, std::pair<...` | `void std::__introsort_loop<std::pair<CCharString, CTCBase::CRegisteredTCInfo> *, std::pair<CCharString, CTCBase::CRegisteredTCInfo>, int, CKeyPairCompareLess<CCharStri...` | descriptive: one-source:caller-binding |
| 0x004EB831 | `CBase_00431f10_Derived_004eb831 & CBase_00431f10_Derived_004eb831::operator=(CBase_0043...` | `CMultiStaticMeshEntryDef & CMultiStaticMeshEntryDef::operator=(CMultiStaticMeshEntryDef const &)` | Ego_r.pdb, FableWin.pdb |
| 0x004FAB40 | `int C2DBoxI::Overlapping(C2DBoxI const &) const` | `bool C2DBoxI::Overlapping(C2DBoxI const &) const` | Ego_r.pdb, FableWin.pdb |
| 0x005303F0 | `void CComponent::RemoveObserverRecursive(void)` | `void NUISystem::CComponent::RemoveObserverRecursive(void)` | Ego_r.pdb, FableWin.pdb |
| 0x00543A40 | `void CIconText::GetSize(Out *)` | `C2DVector NUISystem::CIconText::GetSize(void) const` | FableWin.pdb |
| 0x00546C90 | `void NUISystem::CTextContainer::AddChild(NUISystem::CCountedPointer<NUISystem::CCompone...` | `void NUISystem::CTextContainer::AddChild(CCountedPointer<NUISystem::CComponent> &)` | Ego_r.pdb, FableWin.pdb |
| 0x0054ECB0 | `float NUISystem::CText::CanScroll(bool, C2DBoxF const &)` | `float NUISystem::CText::CanScroll(bool, C2DBoxF &)` | Ego_r.pdb, FableWin.pdb |
| 0x0054FF30 | `void CText::GetSize(Out *)` | `C2DVector NUISystem::CText::GetSize(void) const` | FableWin.pdb |
| 0x00557840 | `void ResetButtonCounts(void)` | `void NUISystem::CKeyRedefiner::ResetButtonCounts(void)` | Ego_r.pdb, FableWin.pdb |
| 0x00557CA0 | `long CKeyRedefiner::GetSubTypeForAction(CActionInputControl const &)` | `NUISystem::CKeyRedefiner::EGameActionSubType NUISystem::CKeyRedefiner::GetSubTypeForAction(CActionInputControl const &) const` | Ego_r.pdb, FableWin.pdb |
| 0x00558DE0 | `void CDraggableInto::ExecuteActions(CRetailList<CCountedActionPointer> *)` | `void NUISystem::CDraggableInto::ExecuteActions(std::list<CCountedPointer<NUISystem::CAction>> *)` | Ego_r.pdb, FableWin.pdb |
| 0x0056E5DE | `int * CTCInventoryExperience::DecrementStatIndicator(void)` | `void CTCInventoryExperience::DecrementStatIndicator(void)` | Ego_r.pdb, FableWin.pdb |
| 0x00578C0F | `void _Fill_SoundEntry(SoundEntry *, SoundEntry *, SoundEntry const &)` | `void std::fill<CTCInventoryExperience::ExperienceSpendInfo *, CTCInventoryExperience::ExperienceSpendInfo>(CTCInventoryExperience::ExperienceSpendInfo *, CTCInventoryE...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00404500 | `void CPersistContext::CheckCRC(char const *)` | 0x004568BC |
| 0x00411F10 | `void std::vector<ETutorialCategory>::_M_fill_insert(ETutorialCategory *, unsigned int, ETutorialCategory const &)` | 0x00412A50 |
| 0x004129F0 | `void std::vector<CActionInputControl>::resize(unsigned int, CActionInputControl const &)` | 0x00412AA0, 0x00412C10, 0x00412C70 |
| 0x0041CFB2 | `CWideString GetTextBySymbol(CCharString const &)` | 0x0041DB84 |
| 0x0042D1B7 | `long & std::map<NUISystem::CComponent *, long, std::less<NUISystem::CComponent *>>::operator[](NUISystem::CComponent ...` | 0x0042D41E |
| 0x00431F10 | `CDefClassBase & CDefClassBase::operator=(CDefClassBase const &)` | 0x004E3FD0 |
| 0x00432EE9 | `std::vector<CCharString> & std::vector<CCharString>::operator=(std::vector<CCharString> const &)` | 0x004E3FD0 |
| 0x00454886 | `std::vector<long> & std::vector<long>::operator=(std::vector<long> const &)` | 13 rows |
| 0x00456903 | `void CPersistContext::Transfer<C3DVector>(C3DVector &)` | 0x00456883 |
| 0x00463950 | `CThingBaseDef & CThingBaseDef::operator=(CThingBaseDef const &)` | 0x00464498, 0x004644C0, 0x00464513 |
| 0x00471E44 | `std::vector<EOpinionAttitudeType> & std::vector<EOpinionAttitudeType>::operator=(std::vector<EOpinionAttitudeType> co...` | 0x00471E17 |
| 0x00471FD9 | `std::_Vector_base<EOpinionAttitudeType>::_Vector_base<EOpinionAttitudeType>(unsigned int const &)` | 0x00471F97 |
| 0x00472038 | `std::_Vector_base<EOpinionAttitudeType>::~_Vector_base<EOpinionAttitudeType>(void)` | 0x00472033 |
| 0x00476497 | `CQuickAccessItemButtonGuiDef * std::__copy_backward_ptrs<CQuickAccessItemButtonGuiDef *, CQuickAccessItemButtonGuiDef...` | 0x00476212 |
| 0x00486024 | `void std::vector<NUISystem::CComponent *>::push_back(NUISystem::CComponent *const &)` | 0x0053FCD0 |
| 0x0049B3B0 | `CTexture * std::vector<CTexture>::erase(CTexture *, CTexture *)` | 0x0049B7F0 |
| 0x0049B5A0 | `void std::vector<CTexture>::_M_fill_insert(CTexture *, unsigned int, CTexture const &)` | 0x0049B7F0 |
| 0x004AE490 | `void std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptCon...` | 0x004AE7B0 |
| 0x004D76B8 | `CCountedPointer<CUnprovenPointee_004d76b8>::~CCountedPointer<CUnprovenPointee_004d76b8>(void)` | 0x004DCEDD |
| 0x004D788D | `std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair<CCharString, CTCBase::CRegisteredTCInfo>(std::pair<CCharStri...` | 0x004E823B |
| 0x004DA61A | `void std::__destroy_aux<CCardPositionsDef *>(CCardPositionsDef *, CCardPositionsDef *, std::__false_type const &)` | 0x004F9D7B |
| 0x004DFCEA | `std::pair<CCharString, CTCBase::CRegisteredTCInfo> * std::__unguarded_partition<std::pair<CCharString, CTCBase::CRegi...` | 0x004E823B |
| 0x004E77B6 | `void std::partial_sort<std::pair<CCharString, CTCBase::CRegisteredTCInfo> *, CKeyPairCompareLess<CCharString, CTCBase...` | 0x004E823B |
| 0x00533B50 | `void NUISystem::CComponent::AddChild(CCountedPointer<NUISystem::CComponent> &)` | 0x00546C90 |
| 0x0077BE40 | `NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::CTCGraphicAppearanceStaticMeshFadeOutOnProximit...` | 0x004D4458 |
| 0x007E3020 | `CTCCameraCollision::CTCCameraCollision(CThing &)` | 0x004D6209 |
| 0x00995030 | `C2DVector CDataInputStream::Read2DVector(void)` | 0x004568BC |
| 0x00A01C10 | `CBaseIntelligentPointer::~CBaseIntelligentPointer(void)` | 0x0043E0A0 |
| 0x013B8ACC | `long NUISystem::CKeyRedefiner::ContextButtonCount` | 0x00557840, 0x00557CA0 |
| 0x013B8AD0 | `long NUISystem::CKeyRedefiner::QuickAccessButtonCount` | 0x00557840, 0x00557CA0 |
| 0x013B8AD8 | `C2DVector NUISystem::CMouseCursor::GPosition` | 0x0055C580 |
| 0x013B8ADC | `C2DVector NUISystem::CMouseCursor::GPosition` | 0x0055C580 |
| 0x013B8B04 | `NUISystem::CComponent *g_pUndoYesNoDialog` | 0x0056E866 |

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Names in one PDB name set (used as proven, noted): 0x0043E0A0, 0x00471F97, 0x00472033, 0x004AA270, 0x004AE0E0, 0x004B85D0, 0x00543A40, 0x0054FF30.
- Descriptive names: 13, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0048A3D0, 0x00525F10; wrong as at HEAD in 0x004DCEDD.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x0048608C: `??$__uninitialized_copy@PAVCDateAndTime@@PAV1@@std@@YIPAVCDateAndTime@@PAV1@00ABU__false_type@0@@Z` (home 0x0040DED0, 58 bytes)
  - 0x0048608C: `??$__uninitialized_fill_n@PAVCDateAndTime@@IV1@@std@@YIPAVCDateAndTime@@PAV1@IABV1@ABU__false_type@0@@Z` (home 0x0040DF00, 37 bytes)
  - 0x0048608C: `??$__copy_backward@PAVCDateAndTime@@PAV1@H@std@@YIPAVCDateAndTime@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` (home 0x00485372, 52 bytes)
  - 0x0048608C: `??$fill@PAVCDateAndTime@@V1@@std@@YIXPAVCDateAndTime@@0ABV1@@Z` (home 0x0048521A, 34 bytes)
  - 0x004DCEDD: `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` (home 0x004A9710, 28 bytes)

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00456903, 0x004AE490.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00404500: 0x0045228F, 0x00452B4D, 0x00456903; 0x00412A50: 0x00412D20; 0x00431F10: 0x00461B98, 0x004EAFC9, 0x004EBBF2, 0x004ED2F1; 0x00432EE9: 0x00432E60, 0x0045C2E8, 0x00465EB3, 0x00E54C50; 0x00454886: 0x0045C2E8, 0x00462E2D, 0x004E4299, 0x0057C9C4; 0x00456903: 0x004DD924; 0x00463950: 0x004644FA; 0x00471E44: 0x0067C980; 0x00497160: 0x00497350, 0x00497620; 0x004AB8B0: 0x006E7920, 0x007173D0, 0x0072EE30, 0x00771DE0, 0x008942C0, 0x0093DFC0, 0x0096EB40, 0x009825F0; 0x004AE0E0: 0x004AE300, 0x004AE490, 0x006E6E50; 0x004AE490: 0x004AE490, 0x004AE550, 0x004AE6C0, 0x004AE710, 0x004AE760, 0x004AE810; 0x004B85D0: 0x00569B30; 0x004C2B90: 0x004C5720; 0x004DA61A: 0x004EBCA9; 0x00533B50: 0x0053D150, 0x005414A0; 0x00557CA0: 0x005586A0; 0x00995030: 0x005DBDA0, 0x00800B90; 0x00A01C10: 31 rows; 0x013B8AD8: 0x0055C560; 0x013B8ADC: 0x0055C560; 0x013B8B04: 0x0056E974.

## 4. Checks

CHECKS?

## Landing

- Queue subject: land: 74 rows take their PDB and STLport names and call by them
- Body: rows
