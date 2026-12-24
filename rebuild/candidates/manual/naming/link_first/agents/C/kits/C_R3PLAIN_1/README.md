# C_R3PLAIN_1: rows that take the names of the PDBs and of STLport, and call by them

Account C link-first kit from the name survey of the landed rows (reader R3, first list). No function changes: every row's own bytes are Fable.exe's before and after. No shared header is edited.

## 1. What changes

Built with `respell_batch.py prep / build` at 99916de19b. 81 rows. 39 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0040FCA0 | `void GFSerialiseVectorBinaryOut<CActionInputControl>(CDataOutputStream &, CRetailVector...` | `void GFSerialiseVectorBinaryOut<CActionInputControl>(CDataOutputStream &, std::vector<CActionInputControl> &)` | Ego_r.pdb, FableWin.pdb |
| 0x00412A50 | `void std::vector<ENavigatorType>::resize(unsigned int, ENavigatorType)` | `void std::vector<ETutorialCategory>::resize(unsigned int, ETutorialCategory const &)` | descriptive: one-source:caller-binding |
| 0x00412AA0 | `void std::vector<CActionInputControl>::resize(unsigned int)` | `void std::vector<CActionInputControl>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb |
| 0x00412C70 | `void GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStreamReader &, CRe...` | `void GFSerialiseVectorBinaryIn<CActionInputControl>(CMemoryDataInputStream &, std::vector<CActionInputControl> &)` | Ego_r.pdb, FableWin.pdb |
| 0x00412D20 | `void GFSerialiseVectorBinaryIn<unsigned long>(CMemoryDataInputStreamReader &, CRetailVe...` | `void GFSerialiseVectorBinaryIn<ETutorialCategory>(CMemoryDataInputStream &, std::vector<ETutorialCategory> &)` | FableWin.pdb |
| 0x0042B52B | `std::_Rb_tree_node<std::pair<CCharString const, CUnprovenValue_0042b52b>> * std::_Rb_tr...` | `std::_Rb_tree_node<std::pair<CCharString const, CCountedPointer<NUISystem::CComponent>>> * std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<NUIS...` | descriptive: one-source:caller-binding |
| 0x0043318D | `void CPersistContext::TransferVectorBinary<CActionInputControl>(std::vector<CActionInpu...` | `void CPersistContext::TransferVectorBinary<CActionInputControl>(std::vector<CActionInputControl> &)` | descriptive: best-evidence:CPersistContext::Transfer<T> one-argument body |
| 0x00440C00 | `void std::__destroy_aux<std::_Deque_iterator<std::pair<CCharString, long>>>(std::_Deque...` | `void std::__destroy_aux<std::_Deque_iterator<std::pair<CCharString, long>, std::_Nonconst_traits<std::pair<CCharString, long>>>>(std::_Deque_iterator<std::pair<CCharSt...` | descriptive: one-source:caller-binding |
| 0x004530BB | `void CGuildMasterDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `void CGuildMasterDef::Transfer(CPersistContext &)` | Ego_r.pdb, FableWin.pdb |
| 0x004568BC | `void CEngineLightingManager_UpdateShadowScene(CEngineLightingManager *, void *, SVec2 *)` | `void CPersistContext::Transfer<C2DVector>(C2DVector &)` | descriptive: one-source:caller-binding |
| 0x00456903 | `void CEngineLightingManager_UpdateShadowScene(CEngineLightingManager *, void *, Vec12 *)` | `void CPersistContext::Transfer<C3DVector>(C3DVector &)` | descriptive: one-source:caller-binding |
| 0x00462F50 | `_AllocateType_char_462f50@12` | `bool * std::vector<bool>::_M_allocate_and_copy<bool const *>(unsigned int, bool const *, bool const *)` | descriptive: one-source:caller-binding |
| 0x00471954 | `CAnimationEntryData * CAnimationEntry(CAnimationEntryData *, void *, CAnimationEntryDat...` | `CAnimationEntry::CAnimationEntry(CAnimationEntry const &)` | Ego_r.pdb, FableWin.pdb |
| 0x00471F97 | `std::vector<EOpinionAttitudeType>::vector<EOpinionAttitudeType>(std::vector<EOpinionAtt...` | `std::vector<EOpinionAttitudeType>::vector<EOpinionAttitudeType>(std::vector<EOpinionAttitudeType> const &)` | FableWin.pdb |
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
| 0x00557CA0 | `long CKeyRedefiner::GetSubTypeForAction(CActionInputControl const &)` | `NUISystem::CKeyRedefiner::EGameActionSubType NUISystem::CKeyRedefiner::GetSubTypeForAction(CActionInputControl const &) const` | Ego_r.pdb, FableWin.pdb |
| 0x00558DE0 | `void CDraggableInto::ExecuteActions(CRetailList<CCountedActionPointer> *)` | `void NUISystem::CDraggableInto::ExecuteActions(std::list<CCountedPointer<NUISystem::CAction>> *)` | Ego_r.pdb, FableWin.pdb |
| 0x0056E5DE | `int * CTCInventoryExperience::DecrementStatIndicator(void)` | `void CTCInventoryExperience::DecrementStatIndicator(void)` | Ego_r.pdb, FableWin.pdb |
| 0x00578C0F | `void _Fill_SoundEntry(SoundEntry *, SoundEntry *, SoundEntry const &)` | `void std::fill<CTCInventoryExperience::ExperienceSpendInfo *, CTCInventoryExperience::ExperienceSpendInfo>(CTCInventoryExperience::ExperienceSpendInfo *, CTCInventoryE...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00404500 | `void CPersistContext::CheckCRC(char const *)` | 0x004568BC, 0x00456903 |
| 0x0040FEF0 | `void CPersistTraits<ETutorialCategory>::TransferBinaryIn(CMemoryDataInputStream &, ETutorialCategory &)` | 0x00412D20 |
| 0x00411F10 | `void std::vector<ETutorialCategory>::_M_fill_insert(ETutorialCategory *, unsigned int, ETutorialCategory const &)` | 0x00412A50 |
| 0x004129F0 | `void std::vector<CActionInputControl>::resize(unsigned int, CActionInputControl const &)` | 0x00412AA0, 0x00412C10, 0x00412C70 |
| 0x0041CFB2 | `CWideString GetTextBySymbol(CCharString const &)` | 0x0041DB84 |
| 0x0042D1B7 | `long & std::map<NUISystem::CComponent *, long, std::less<NUISystem::CComponent *>>::operator[](NUISystem::CComponent ...` | 0x0042D41E |
| 0x00431F10 | `CDefClassBase & CDefClassBase::operator=(CDefClassBase const &)` | 0x004E3FD0 |
| 0x00432EE9 | `std::vector<CCharString> & std::vector<CCharString>::operator=(std::vector<CCharString> const &)` | 0x004E3FD0 |
| 0x00454886 | `std::vector<long> & std::vector<long>::operator=(std::vector<long> const &)` | 14 rows |
| 0x00463950 | `CThingBaseDef & CThingBaseDef::operator=(CThingBaseDef const &)` | 0x00464498, 0x004644C0, 0x00464513 |
| 0x00471E44 | `std::vector<EOpinionAttitudeType> & std::vector<EOpinionAttitudeType>::operator=(std::vector<EOpinionAttitudeType> co...` | 0x00471E17 |
| 0x00471FD9 | `std::_Vector_base<EOpinionAttitudeType>::_Vector_base<EOpinionAttitudeType>(unsigned int const &)` | 0x00471F97 |
| 0x00476497 | `CQuickAccessItemButtonGuiDef * std::__copy_backward_ptrs<CQuickAccessItemButtonGuiDef *, CQuickAccessItemButtonGuiDef...` | 0x00476212 |
| 0x00486024 | `void std::vector<NUISystem::CComponent *>::push_back(NUISystem::CComponent *const &)` | 0x0053FCD0 |
| 0x0049B3B0 | `CTexture * std::vector<CTexture>::erase(CTexture *, CTexture *)` | 0x0049B7F0 |
| 0x0049B5A0 | `void std::vector<CTexture>::_M_fill_insert(CTexture *, unsigned int, CTexture const &)` | 0x0049B7F0 |
| 0x004AE490 | `void std::_Rb_tree<long, std::pair<long const, CScriptConversation>, std::_Select1st<std::pair<long const, CScriptCon...` | 0x004AE7B0 |
| 0x004D788D | `std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair<CCharString, CTCBase::CRegisteredTCInfo>(std::pair<CCharStri...` | 0x004E823B |
| 0x004DA61A | `void std::__destroy_aux<CCardPositionsDef *>(CCardPositionsDef *, CCardPositionsDef *, std::__false_type const &)` | 0x004F9D7B |
| 0x004DFCEA | `std::pair<CCharString, CTCBase::CRegisteredTCInfo> * std::__unguarded_partition<std::pair<CCharString, CTCBase::CRegi...` | 0x004E823B |
| 0x004E77B6 | `void std::partial_sort<std::pair<CCharString, CTCBase::CRegisteredTCInfo> *, CKeyPairCompareLess<CCharString, CTCBase...` | 0x004E823B |
| 0x00533B50 | `void NUISystem::CComponent::AddChild(CCountedPointer<NUISystem::CComponent> &)` | 0x00546C90 |
| 0x0077BE40 | `NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::CTCGraphicAppearanceStaticMeshFadeOutOnProximit...` | 0x004D4458 |
| 0x007E3020 | `CTCCameraCollision::CTCCameraCollision(CThing &)` | 0x004D6209 |
| 0x00995030 | `C2DVector CDataInputStream::Read2DVector(void)` | 0x004568BC |
| 0x009950F0 | `C3DVector CDataInputStream::Read3DVector(void)` | 0x00456903 |
| 0x013B8ACC | `long NUISystem::CKeyRedefiner::ContextButtonCount` | 0x00557CA0 |
| 0x013B8AD0 | `long NUISystem::CKeyRedefiner::QuickAccessButtonCount` | 0x00557CA0 |
| 0x013B8AD8 | `C2DVector NUISystem::CMouseCursor::GPosition` | 0x0055C580 |
| 0x013B8ADC | `C2DVector NUISystem::CMouseCursor::GPosition`+4 (Y) | 0x0055C580 |
| 0x013B8B04 | `NUISystem::CComponent *g_pUndoYesNoDialog` | 0x0056E866 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00462F50 - -> /O2 /Oy /W3 /Gr, 0x004E823B - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** In these rows the new name needs the class of the name, and that class has a shared header. The row's local class goes and the shared one is included, with opt-ins the header already has. The own function was compiled both ways and is the same.

| Row | Class or container | Header |
|---|---|---|
| 0x0040FCA0 | std::vector<CActionInputControl> | stlport/fable_containers.h |
| 0x00412C70, 0x00412D20 | CDataInputStream, CMemoryDataInputStream, std::vector | engine/CMemoryDataInputStream.h, stlport/fable_containers.h |
| 0x00471954 | CAnimationEntry (CIVCountedPointer) | engine/CAnimationEntry.h |
| 0x00456903 | CPersistContext; it was a free function on a class of the wrong name (CEngineLightingManager) | engine/CPersistContext.h, engine/CMemoryDataInputStream.h, engine/CDataOutputStream.h |
| 0x004FAB40 | C2DBoxI; the body is the one of the header | engine/C2DBoxI.h |
| 0x004AA270 | CDataInputStream, CMemoryDataInputStream; ESaveType | engine/CMemoryDataInputStream.h, engine/CWorld.h |
| 0x004AE0E0 | CScriptConversation; the destructor is the implicit one | engine/CScriptConversation.h |
| 0x004B85D0 | CDataInputStream, CMemoryDataInputStream, CPersistTraits | engine/CMemoryDataInputStream.h, engine/CPersistTraits.h |
| 0x004D4458 | CTCBase | engine/CTCBase.h |
| 0x004D6209 | CTCBase | engine/CTCBase.h |
| 0x004DFC42, 0x004E823B | CTCBase::CRegisteredTCInfo, CKeyPairCompareLess, the STLport introsort texts | engine/CTCBase.h, stlport/fable_containers.h |
| 0x004E3FD0 | CDefClassBase, std::vector<CCharString> | engine/CDefClassBase.h, stlport/fable_containers.h |
| 0x00462F50 | std::vector<bool>; the body is STLport's own `_M_allocate_and_copy` | stlport/fable_containers.h |
| 0x0053FCD0 | NUISystem::CViewport and its bases; the call through slot 90 is SetParentViewport there, not SetParent as the landed text had it | engine/NUISystem_CViewport.h |
| 0x00543A40, 0x0054FF30 | C2DVector | engine/C2DVector.h |
| 0x00578C0F | CTCInventoryExperience::ExperienceSpendInfo | engine/CTCInventoryExperience.h |
| 0x004568BC | as 0x00456903, for C2DVector | the same, and engine/C2DVector.h |
| 0x00456883 | C2DVector and C3DVector; named members replace the offsets | engine/C2DVector.h, engine/C3DVector.h |
| 0x004530BB | CGuildMasterDef derives from CSubDefClassBase; Transfer is its virtual member | engine/CSubDefClassBase.h |
| 0x0046EE6A | CQuickAccessItemButtonGuiDef, C2DVector, CPersistContext | engine/CQuickAccessItemButtonGuiDef.h, engine/CPersistContext.h |
| 0x0048A3D0, 0x00525F10 | CIntelligentPointer | engine/CIntelligentPointer.h |
| 0x0042B52B | CCountedPointer | engine/CCountedPointer.h |
| 0x0047232B, 0x0049B7F0 | std::uninitialized_fill_n, std::vector<CTexture> | stlport/fable_containers.h |
| 0x00558DE0 | std::list, CCountedPointer<NUISystem::CAction> | stlport/fable_containers.h, engine/CCountedPointer.h |
| 0x004E189C | CTCVolumeContainmentTrackerDef; operator= is the implicit one | engine/CTCVolumeContainmentTrackerDef.h |
| 0x004EB831 | CMultiStaticMeshEntryDef; operator= is the implicit one | engine/CMultiStaticMeshEntryDef.h |
| 0x0045473F, 0x0045CB1C, 0x0045D505, 0x00460A19, 0x0046051D, 0x004E1DDC, 0x004E2391, 0x004E2447, 0x004E2C08, 0x004E2C52, 0x004E2CE4, 0x004E2E0D, 0x004E316D, 0x0057C9C4 | std::vector<long>; the local CLongVector goes | stlport/fable_containers.h |
| 0x00412A50 | std::vector<ETutorialCategory>; the new name `resize(n, const ETutorialCategory&)` is in no PDB, see below | none |

In 0x00471E17, 0x004AE7B0, 0x004C2B90 and 0x005303F0 the class stays a local one, as at HEAD, and takes its real name.

**0x00412A50.** The landed name was resize of a vector of ENavigatorType with the value passed by value, which FableWin.pdb has. The element type follows from the caller 0x00412C50, resize(n) of the vector of ETutorialCategory. That the value goes by address follows from the bytes: 0x00412C58 `lea eax,[esp]` and `push eax` come before the call at 0x00412C65. The third caller, 0x00412AE0, has no landed row; it passes the address too. The spelling follows from the STLport template.

**New names in no PDB, compared with the PDB names of the same function and class.** 27 names are in no PDB, and for five of them a PDB has the same function with another signature. In each case retail's bytes decide:

| Address | New signature | PDB signature | Bytes |
|---|---|---|---|
| 0x004568BC | Transfer(C2DVector&) | Transfer(const char*, C2DVector&) | one argument, `ret 4` at 0x00456900; the key string is the constant pushed for CheckCRC |
| 0x00456903 | Transfer(C3DVector&) | Transfer(const char*, C3DVector&) | one argument, `ret 4`, three words copied into it; the key string is the constant pushed for CheckCRC |
| 0x0049B3B0 | erase(CTexture*, CTexture*) | the same with checked iterators | the PDB builds use another library; the STLport of retail uses plain pointers |
| 0x004129F0 | resize(n, const CActionInputControl&) | resize(n), resize(n, CActionInputControl) | an element has 28 bytes (0x00412A19 `imul edx,edx,1Ch`), the function ends in `ret 8` |
| 0x00412A50 | resize(n, const ETutorialCategory&) | resize(n), resize(n, ETutorialCategory) | see above |

**0x006E7820 (WaitForCameraMessage)** is in the kit for its local template only. It expands `FindMostRecentMessage<CMessageEventFilter_IsOfType>` of 0x004AB8B0 and keeps a pick-any copy of it, under the old name that this kit takes away. The template has the signature of both PDBs now, const and with a const event as result. The function's own bytes and name do not change, and the copy has the bytes of 0x004AB8B0.

**Tests.** Four tests changed with the names: 0x00462F50, 0x0047232B, 0x0054ECB0 and 0x00578C0F. They call the function by its new name and check the same as before. The tests of 0x004568BC and 0x00456903 are written anew, because they modelled the wrong class CEngineLightingManager. They check the same cases: load, save, any other mode, and the empty key.

0x00471954 and 0x004FAB40 change their COMDAT selection: the copy constructor of CAnimationEntry is implicit now, as in the PDB class, and C2DBoxI::Overlapping is the body in the class, so the compiler emits both pick-any where the landed texts defined them strong. Landed units outside the kit hold pick-any copies under these names, and a strong definition beside them would clash in the link. A small function in an unnamed namespace makes the compiler emit each of them, and the same for the implicit or inline functions in 0x004AE0E0, 0x004E189C and 0x004EB831. These helpers are not retail functions.

**Four callers come with their homes.** Own name and bytes stay, only their copy or call changes: the copy of a kit function that each of them emitted beside its own code goes, or becomes the home's. Under the new names these copies would meet their homes in the link, and they were other bytes:

| Row | Home | Now |
|---|---|---|
| 0x004EDE2B, 0x004EDF0A | 0x004EB831 CMultiStaticMeshEntryDef::operator= | resize is declared only (opt-ins the header has), so the insert code with the copy is no longer emitted |
| 0x00B3C5D0 | 0x0049B7F0 vector<CTexture>::resize(n) | declared only, by a specialisation in the row |
| 0x004FF150 | 0x004FAB40 C2DBoxI::Overlapping | the body of the header with the home's bytes (an opt-in the header has) |

0x004E823B gets /Gr. Fable.exe shows it: at 0x004E82BB the call of partial_sort 0x004E77B6 has `first` in ecx (0x004E825A `mov ecx,ebx`), `middle` in edx (0x004E82B9 `mov edx,edi`), and `last` and the comparator on the stack (0x004E82B8 `push edi`, 0x004E8257 `push [ebp+10h]`). No `add esp` follows, so the callee cleans the stack. That is __fastcall for a free function template which STLport writes without a calling convention, so the unit was compiled with /Gr. The same holds for the calls of 0x004DFC42 and 0x004DFCEA in this function.

0x00462F50 gets /Gr for the same reason: its call of `__uninitialized_copy` 0x00462F1F has `first` in ecx (0x00462F69), `last` in edx (0x00462F66), the result and the tag on the stack (0x00462F70, 0x00462F6F), and no `add esp` follows.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Names in one PDB name set (used as proven, noted): 0x00412D20, 0x00471F97, 0x004AA270, 0x004AE0E0, 0x004B85D0, 0x00543A40, 0x0054FF30.
- Descriptive names: 14, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0048A3D0, 0x004EDE2B, 0x00525F10; wrong as at HEAD in 0x004EDF0A.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x004EDF0A: `??_GCDefPointeeBase@@UAEPAXI@Z` (home 0x0042D9A0, 37 bytes)
  - 0x004EDF0A: `??_GCMultiStaticMeshEntryDef@@UAEPAXI@Z` (home 0x004EB8A1, 37 bytes)
  - 0x004FF150: `?_M_insert_overflow@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKABKABU__true_type@2@I_N@Z` (home 0x00464ACE, 216 bytes)
  - 0x00B3C5D0: `??0?$vector@_NV?$allocator@_N@std@@@std@@QAE@IAB_NABV?$allocator@_N@1@@Z` (home 0x00451583, 82 bytes)
  - 0x00B3C5D0: `?_M_insert_overflow@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKABKABU__true_type@2@I_N@Z` (home 0x00464ACE, 216 bytes)
  - 0x00B3C5D0: `?_M_insert_overflow@?$vector@EV?$allocator@E@std@@@std@@IAEXPAEABEABU__true_type@2@I_N@Z` (home 0x00485B6C, 218 bytes)
  - 0x00B3C5D0: `?_M_fill_insert@?$vector@KV?$allocator@K@std@@@std@@QAEXPAKIABK@Z` (home 0x004649A3, 282 bytes)
  - 0x00B3C5D0: `?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z` (home 0x00485F3A, 246 bytes)
  - 0x00B3C5D0: `?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z` (home 0x00464931, 87 bytes)
  - 0x00B3C5D0: `?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z` (home 0x00486189, 85 bytes)
  - 0x00B3C5D0: `?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z` (home 0x004861DF, 25 bytes)
  - 0x00B3C5D0: `?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z` (home 0x00B3BE10, 1609 bytes)

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x004AE490, 0x009950F0.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00404500: 0x0045228F, 0x00452B4D; 0x00431F10: 0x00461B98, 0x004EAFC9, 0x004EBBF2, 0x004ED2F1; 0x00432EE9: 0x00432E60, 0x0045C2E8, 0x00465EB3, 0x00E54C50; 0x00454886: 0x0045C2E8, 0x00462E2D, 0x004E4299; 0x00463950: 0x004644FA; 0x00471E44: 0x0067C980; 0x00497160: 0x00497350, 0x00497620; 0x004AB8B0: 0x007173D0, 0x0072EE30, 0x00771DE0, 0x008942C0, 0x0093DFC0, 0x0096EB40, 0x009825F0; 0x004AE0E0: 0x004AE300, 0x004AE490, 0x006E6E50; 0x004AE490: 0x004AE490, 0x004AE550, 0x004AE6C0, 0x004AE710, 0x004AE760, 0x004AE810; 0x004B85D0: 0x00569B30; 0x004C2B90: 0x004C5720; 0x004DA61A: 0x004EBCA9; 0x00533B50: 0x005414A0; 0x00995030: 0x005DBDA0, 0x00800B90; 0x009950F0: 0x00A2F2D0; 0x013B8ACC: 0x00557840; 0x013B8AD0: 0x00557840; 0x013B8AD8: 0x0055C560; 0x013B8ADC: 0x0055C560; 0x013B8B04: 0x0056E974.
- 0x0048608C was on the list and stays as landed: the new text turned its own copy of `__uninitialized_fill_n<CDateAndTime*>` from strong to pick-any, and that copy differs from its home 0x0040DF00. The row's own name does not change.
- 0x013B8AD8 keeps two names, as at HEAD: 0x0055C580 takes `CMouseCursor::GPosition` here, 0x0055C560 still reads `g_mousePositionX`. That row comes with a later kit, because it also calls 0x0041A8D0, whose name changes there.
- 0x009950F0 is landed as a member of the row's own CDataInputStreamReader; its name is CDataInputStream::Read3DVector, as 0x00456903 and 11 other landed calls say. The home needs a declaration in engine/CDataInputStream.h and comes with a kit for that header.
- 0x004AE490 keeps the name of its own class for the tree of CScriptConversation, which 0x004AE7B0 calls by the STLport name `_Rb_tree::_M_erase`: five more callers (0x004AE550, 0x004AE6C0, 0x004AE710, 0x004AE760, 0x004AE810) have to change with it, two of them need a header.
- 0x013B8ACC and 0x013B8AD0 take their names in 0x00557CA0 (`CKeyRedefiner::ContextButtonCount`, `QuickAccessButtonCount`); 0x00557840, which clears them, still uses two older names, as at HEAD the two rows differed too. It needs engine/NUISystem_CKeyRedefiner.h and comes with a kit for that header.
- Copies beside the own function that differ from their home and are used: 12, at HEAD 19, none new. 0x004EDF0A: 0x0042D9A0 and 0x004EB8A1, slot 0 of the two class tables that the row stores. 0x004FF150: 0x00464ACE. 0x00B3C5D0: 0x00451583, 0x00464ACE, 0x00485B6C, 0x004649A3, 0x00485F3A, 0x00464931, 0x00486189, 0x004861DF, 0x00B3BE10. The linker takes the home where the names agree; the texts of these rows are later work.
- Five homes of the first version of this kit stay as landed, with the two rows that came for them (0x00471F60, 0x004DCEDD): 0x0043E0A0 `~CIntelligentPointer<CThing>`, 0x00450BBA `~CAnimationEntry`, 0x0047200D (deleting destructor of COpinionDeedReactionDef), 0x00472033 `~vector<EOpinionAttitudeType>` and 0x004D76B8 `~CCountedPointer<NBBBMaths::CLinearSpline>`. 49 landed rows keep copies under these names that differ from the homes, one of them used (0x00479574). The homes take their names together with the cure of those rows, in C_COPYHOMES_1.
- usedcopies.py prints no NONAME line for these rows.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal in all 81.
- Behaviour tests (`logs/kit_tests.log`): 81 of 81 pass.
- Class tables: five rows store class tables at HEAD, four with the kit (0x004EDE2B no longer needs its own). Wrong slots 6 at HEAD, 2 now: slot 0 of the two tables of 0x004EDF0A, as at HEAD. All tables have the length of Fable.exe. No row of the kit stands in the list of wrong and short class tables.
- Call targets: 332 references, 0 to a wrong address, 0 without a home, 2 to a stand-in name. Two callees have a home under another name, as listed in 3: 0x009950F0 (from 0x00456903) and 0x004AE490 (from 0x004AE7B0). Row data: 81 rows, 0 differ.
- Table lines: 86 in TABLE_CHANGES.tsv. The build tool had kept two old lines, `?Transfer@CPersistContext@@QAEXAAVC2DVector@@@Z` (0x004568BC) and `...C3DVector...` (0x00456903), because 11 landed rows without a census entry have the text `CPersistContext::Transfer` (0x00619890 0x0064DD4D 0x0065CE9B 0x0065F152 0x006BAB80 0x0076BDD0 0x007B2800 0x007CE730 0x00808520 0x00927BE0 0x009439D0); their census is filled now, none of them binds the two names, and both lines are deleted.
- Names against the PDB signatures (`pdb_sig_check.py`): five names with another signature, the five of the table in 1.
- Local classes (`local_models.py`): 81 row sources, 0 new models, OK.
- Step 6b, run ahead of the gate: 81 row objects, 0 clashes, 0 outside copies that differ. Four pairs that clash at HEAD already stay as they are, because the names are not of this kit: 0x0040FCA0 with 0x00405D60 (CActionInputControl::TransferBinaryOut), 0x004FF150 with 0x004FB160 (CWorldMap::AreaCoversOneLevel), 0x00B3C5D0 with 0x00B3BE10 and 0x00B3C4B0 (BuildAlphaStippleTexture, BuildHWStipplePatterns).
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 5571740ef8 (`logs/land_check.log`), stage sha 34075e6684.

## Outside copies

Step 6b compared 30 copies of the kit's new names in landed objects outside the kit. All are identical to their home.

## Landing

- Queue subject: land: 81 rows take their PDB and STLport names and call by them
- Body: 76 rows from the name survey of the landed rows, four callers that come with their homes, and 0x006E7820, which keeps a copy of a renamed template. 39 functions get the name of the PDBs, of STLport or, where no source has one, a descriptive name with its basis; the others keep their name and call by better names. No function changes, no shared header changes. 45 rows leave their local class for the shared one, and 0x00462F50 and 0x004E823B are compiled with /Gr, as their calls in Fable.exe show.
