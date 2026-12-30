# C_ONE_05: 40 addresses with several names or a stand-in keep one

Account C kit. 53 rows (and 4 thin rows whose text does not change: 0x00643D0C, 0x00645099, 0x00646580 and 0x0064AE80 include 0x00651B04), 3 respelled tests, 7 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name.

**On top: open work and what needs reading**

- **OPEN WORK, 19 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"): 0x0041C700 0x004347D0 0x00517810 0x00566DC0 0x00569A80 0x0056A290 0x0056A320 0x0056A5C0 0x0056A740 0x00711D70 0x009BDFA0 0x009D7A90 0x009D7B80 0x009D7E50 0x00A03870 0x00A0A550 0x00A0A610 0x00A70130 0x00A8D190. These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function.
- **31 rows change in names only** and keep the old test too (reason "names only"). Three rows have a test that links their object, respelled with the names: 0x00567F80 0x006C4CE0 0x009F7330.
- **Five homes go from strong to pick-any** (HOME_CHANGE.tsv), all five inline in a header of FableWin.pdb: 0x0041C700 `CGraphicFrame::~CGraphicFrame` (lib_graphic_frame.hpp line 102), 0x004347D0 `C3DVector::ToC2DCoordI` (lib_coord.hpp 387-389), 0x00A8D190 `CScopedMemoryHandle::~CScopedMemoryHandle` (lib_handle_based_memory_pool.hpp line 221), 0x00A03870 `CScopedMemoryHandle::Clear` (the same file, line 224), 0x00A0A610 `CMeshBankManager::CMeshDataBankInfo::Sizeof` (lib_mesh_bank_manager.hpp line 35). The template instances and the deleting destructor 0x0056A740 become pick-any by their kind.
- **Eight rows become thin rows**, because the object of a landed row holds the function under its right name: 0x0041C700 of 0x0041C090, 0x004347D0 of 0x007AA880, 0x00517810 of 0x0051D240, 0x0056A740 of 0x00562FF0, 0x00711D70 of 0x00711E30, 0x00A03870 of 0x00A039F0, 0x00A0A610 of 0x00A0A550, 0x00A8D190 of 0x00A8D7C0.
- **Copies without a home: 201 in 16 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 101 (no proof of the name; in 3 of them only 4 bytes are fixed); not found: 21; too short to search: 79.
- **Ten copies differ from another variant of the same name in other landed objects**: `std::_Destroy(CGraphicFrame*)` in 0x0041C700; the `C3DVector` constructor, `std::__copy_trivial`, `std::__stl_throw_out_of_range` and five members of the bitset (`_S_whichword`, `_S_whichbit`, `_S_maskbit`, `_M_getword`, `_Unchecked_test`) in 0x004347D0; `CIVCountedPointeeBase::Release` in 0x00711D70. No other variant was tried.
- **0x004347D0 is `C3DVector::ToC2DCoordI`, not `C2DVector`:** the body reads only x and y, which stand at the same place in both classes, so the neighbours decide. It stands behind the constructor of `C2DBoxI` 0x00434740, and display_engine.obj of FableWin.pdb has the two in that order (numbers 23 and 24). Three addresses have this body. 0x00405F40 is the one of `C2DVector` (FableWin.pdb has it only in user_profile_manager.obj, number 175, lib_coord.hpp 401-403; the address stands directly in front of the functions of CUserProfileManager). 0x004347D0 is the one of `C3DVector` (display_engine.obj, number 24, lib_coord.hpp 387-389). 0x00C46ED0 stands among libpk's grid functions, has no caller, and libpk has no PDB; it keeps its present name in this kit and gets a descriptive one with the libpk rows.
- **0x00A8D190 is the destructor of `CScopedMemoryHandle`, 0x00A03870 is `Clear`:** Fable.exe has the body twice, and one name can stand only once. 0x00A03870 stands among the functions of lib_handle_based_memory_pool.obj, where FableWin.pdb has `Clear` (number 19, .hpp line 224). 0x00A8D190 stands among the counted pointers of the mesh file; there (lib_3d_mesh_2.obj, number 103) FableWin.pdb has the destructor and no `Clear`. At HEAD both rows were called `Clear`; with this kit the name is left once, at 0x00A03870. That row respells nothing and is on the builder's `--model` list: its strong home would clash with the inline copy of `Clear` in the object of 0x00A8D190.
- **Old debt that stays: seven unused copies in rows outside the kit differ from their homes, as at HEAD** (step 6b lists them, nothing refers to them): `~CGraphicFrame` (home 0x0041C700) in 0x0041AC20 0x009FE380 0x009FE780 0x009FF220 0x00A69F70 0x00B2D330, and `~CScopedMemoryHandle` (home 0x00A8D190) in 0x00AC3BD0. DIFFCOPY_OK.txt has each one with its evidence: the same calls, registers and memory, only the destroyed object itself keeps its old value in three of them. The copy in 0x0041AC20 stands before its home in link_order.txt; see "Landing".
- **Two groups of four STLport functions are named by their order** (DESCRIPTIVE.tsv, header-template-instance; STLport's tree is in no PDB). Over the `_M_erase` 0x00569A80 stand 0x00569DF0, 0x0056A290, 0x0056A320 and 0x0056A5C0, over 0x009D7430 stand 0x009D7670, 0x009D7A90, 0x009D7B80 and 0x009D7E50. The first two of a group have the same bytes, and so have the last two. They are `clear` of the tree, `clear` of the map or set, the tree's destructor and the container's destructor, in the order of the landed 0x008832C0, 0x00883C20, 0x00883D60 and 0x00884220. The container's destructors have a name in FableWin.pdb. The rows use the shared STLport tree now, not a local struct.
- **0x00A0A550 is `GFSizeof<const CMeshBankManager::CMeshDataBankInfo>`, 0x00A0A610 the member `Sizeof` it calls**, both 50 equal bytes. FableWin.pdb (one PDB name set), lib_mesh_bank_manager.obj, has them as numbers 79 (lib_sizeof.hpp 37-39) and 80. The member's body stands in engine/CMeshBankManager.h now, written with `GFPSizeof` and `GFSizeof`, whose instances for these types follow in the same object (numbers 81, 82 and 84).
- **0x00B90700 `DrawDebugVisibilityTestBox` changes only its access letter:** Ego_r.pdb, FableWin.pdb and Ego_d.pdb have it private; HEAD called it public. Its one caller 0x00B91140 is a row of the kit too.
- **The other lines of DESCRIPTIVE.tsv** are template instances whose types follow from their users.
- **Own names that stay stand-ins:** 0x00567800, 0x009F7CE0 and other callers keep the name they have at HEAD; no second source gives a better one yet.
- **Declarations without layout and casts:** 8 rows declare the called container instance (`std::_List_base`, `std::_Rb_tree`) without a layout and call it through a cast: 0x005625F0 0x00562FF0 0x00567800 0x00567F80 0x009D5A90 0x009F7330 0x009F7AA0 0x009F7CE0. 0x006622C0 has one cast more. The classes round these calls stood at HEAD. No class with a shared header is new as a local class.
- **Outside callers that keep an old name mean another address.** At HEAD one name stood on two addresses in five cases; the kit gives the wrong one its own name. Read in Fable.exe: 0x009FE440 and 0x009FE6C0 call 0x00A00B90 (not 0x0041C700), 0x00454B4C and 0x00677360 call 0x00450BA0 (not 0x00A7DAD0 or 0x00A7DAF0), 0x005AD305 calls 0x005157F0 (not 0x00517810), 0x00A0D810 calls 0x00A0D530 (not 0x00A0D5F0), 0x00A71910 calls 0x00A6F390 (not 0x00A70130). `CIntelligentPointer<CThing>`'s constructor stays the name of 0x004B6830; 0x006C4CE0 is the one of `CPersistTraits`.
- **The one group that `callkit.py` names is no open caller:** it counts two calls of 0x009F7330 to 0x009C20C0. They stand at 0x009C20F9 and 0x009C211F, behind the end of that row (41 bytes, to 0x009C20E9), in code that has no row yet.
- **0x009A0880 (`CCharString::SetString`) is not in this kit:** it is an ordinary function of lib_char_string.cpp, and the shared header that defines it inline has to change first (C_ONE_15). 0x0051D2D0 got its name with C_NTEXT_8.

## 1. What changes

57 rows. 34 functions take another name; the others keep theirs and only call by better names. Shared headers: 7 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ONE_05.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0041C700 | `void CGraphicFrame::UnInitialise(void)` | `CGraphicFrame::~CGraphicFrame(void)` | FableWin.pdb, Ego_d.pdb |
| 0x004347D0 | `C2DCoordI C2DVector::ToC2DCoordI(void) const` | `C2DCoordI C3DVector::ToC2DCoordI(void) const` | FableWin.pdb, Ego_d.pdb |
| 0x00517810 | `std::set<long, std::less<long>>::set<long, std::less<long>>(void)` | `CStaticMapGenerationVisibiilityInfo::CMapDesc::CMapDesc(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00566DC0 | `void CRetailList_00566dc0::Clear(void)` | `void std::_List_base<CTCHeroOnlineScoreboard::CClanInfo>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00569A80 | `void CRetailTree_erase00569a80::Erase(CRetailTree_erase00569a80::node *)` | `void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float,...` | descriptive: best-evidence:header-template-instance |
| 0x00569DF0 | `void clear_00569df0(CTCCarryable *)` | `void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float,...` | descriptive: best-evidence:header-template-instance |
| 0x0056A290 | `void clear_0056a290(CTCCarryable *)` | `void std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActiv...` | descriptive: best-evidence:header-template-instance |
| 0x0056A320 | `CRetailTree_erase00569a80::~CRetailTree_erase00569a80(void)` | `std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWid...` | descriptive: best-evidence:header-template-instance |
| 0x0056A5C0 | `CRetailTree_erase00569a80::~CRetailTree_erase00569a80(void)` | `std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>,...` | FableWin.pdb, Ego_d.pdb |
| 0x0056A740 | `void * CTCHeroOnlineScoreboard::ScalarDeletingDestructor(unsigned int)` | `void * CTCHeroOnlineScoreboard::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006622C0 | `bool CClass_006622c0::CCombatAction_IsToCauseRecoilCommon(void)` | `bool CThingCreatureBase::IsInvulnerableDuringGenericResponse(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006C4CE0 | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(void)` | `CPersistTraits<CIntelligentPointer<CThing>>::CPersistTraits<CIntelligentPointer<CThing>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00711D70 | `std::list<CAnimSet>::list<CAnimSet>(std::list<CAnimSet> const &)` | `CAnimateThing::CDelayedAnimation::CDelayedAnimation(CAnimateThing::CDelayedAnimation const &)` | FableWin.pdb, Ego_d.pdb |
| 0x008E3150 | `void std::swap<C3DVector>(C3DVector &, C3DVector &)` | `void std::iter_swap<C3DVector *, C3DVector *>(C3DVector *, C3DVector *)` | FableWin.pdb, Ego_d.pdb |
| 0x009BDFA0 | `CSubTitle::~CSubTitle(void)` | `void std::_Destroy<CSubTitle>(CSubTitle *)` | descriptive: best-evidence:header-template-instance |
| 0x009D7670 | `void clear_009d7670(CTCCarryable *)` | `void std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x009D7A90 | `void clear_009d7a90(CTCCarryable *)` | `void std::set<CBankFileAsyncData *, std::less<CBankFileAsyncData *>>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x009D7B80 | `CRetailTree_erase009d7430::~CRetailTree_erase009d7430(void)` | `std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>>::~_Rb_tree<CBankFileAsyncData *, CBank...` | descriptive: best-evidence:header-template-instance |
| 0x009D7E50 | `CRetailTree_erase009d7430::~CRetailTree_erase009d7430(void)` | `std::set<CBankFileAsyncData *, std::less<CBankFileAsyncData *>>::~set<CBankFileAsyncData *, std::less<CBankFileAsyncData *>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x009F4C60 | `bool CInputManager::IsJoystickEventInQueue(long, long, CInputEvent *, long)` | `bool CInputManager::IsJoystickEventInQueue(EInputEventType, long, CInputEvent &, long) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A0A550 | `unsigned long SNamedCountedPointer::NamedCountedPointerSizeof(void) const` | `unsigned long GFSizeof<CMeshBankManager::CMeshDataBankInfo const>(CMeshBankManager::CMeshDataBankInfo const &)` | FableWin.pdb, Ego_d.pdb |
| 0x00A0A610 | `unsigned long SNamedCountedPointer::NamedCountedPointerSizeof(void) const` | `unsigned long CMeshBankManager::CMeshDataBankInfo::Sizeof(void) const` | FableWin.pdb, Ego_d.pdb |
| 0x00A0D5F0 | `void CInputProcessManager::RemoveAllInputProcesses(void)` | `void CInputProcessManager::StopAllScansAndRemoveAllInputProcesses(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A0DFC0 | `void CJoystickPositionTracker::Push(CInputEvent const &)` | `void CJoystickPositionTracker::FrameUpdate(CInputEvent const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A70130 | `std::pair<CCharString, C3DMeshVolume>::~pair<CCharString, C3DMeshVolume>(void)` | `void std::_Destroy<std::pair<CCharString, C3DMeshVolume>>(std::pair<CCharString, C3DMeshVolume> *)` | FableWin.pdb, Ego_d.pdb |
| 0x00A7DAD0 | `CThingComponentSet::~CThingComponentSet(void)` | `CSmallVector<CANavQuadTreeNode const *, 8>::~CSmallVector<CANavQuadTreeNode const *, 8>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A7DAF0 | `CThingComponentSet::~CThingComponentSet(void)` | `void CSmallVector<CANavQuadTreeNode const *, 8>::Clear(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A7EF90 | `void std::swap<std::pair<unsigned __int64, bool>>(std::pair<unsigned __int64, bool> &, ...` | `void std::iter_swap<std::pair<unsigned __int64, bool> *, std::pair<unsigned __int64, bool> *>(std::pair<unsigned __int64, bool> *, std::pair<unsigned __int64, bool> *)` | FableWin.pdb, Ego_d.pdb |
| 0x00A8D190 | `void CScopedMemoryHandle::Clear(void)` | `CScopedMemoryHandle::~CScopedMemoryHandle(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00B2FA40 | `void CV_BanditTollScript::Init(SOcclusionRecord *)` | `void CEnginePrimitiveOcclusionManager::SetAsVisible(CEnginePrimitiveOcclusionInfo &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B906C0 | `void CEnginePrimitiveManagerOcclusionBase::DrawVisibilityTestBox(void *, void *)` | `void CEnginePrimitiveManagerOcclusionBase::DrawVisibilityTestBox(CMatrix3x4 const &, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B90700 | `void CEnginePrimitiveManagerOcclusionBase::DrawDebugVisibilityTestBox(CMatrix3x4 const ...` | `void CEnginePrimitiveManagerOcclusionBase::DrawDebugVisibilityTestBox(CMatrix3x4 const &, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B91140 | `void CEnginePrimitiveManagerOcclusionBase::RenderBoundingBox(CEngineInternalPrimitiveOc...` | `void CEnginePrimitiveManagerOcclusionBase::RenderBoundingBox(CEngineInternalPrimitiveOcclusionBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B92450 | `void CEngineSceneGridCell::DeleteOcclusionGroup(long, bool)` | `void CEngineSceneGridCell::DeleteOcclusionGroup(EEngineOcclusionLayer, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00562FF0 | `CTCHeroOnlineScoreboard::~CTCHeroOnlineScoreboard(void)` | 0x0056A740 |
| 0x00566110 | `void std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScor...` | 0x00562FF0 |
| 0x00566E10 | `void std::_List_base<CTCHeroOnlineScoreboard::CClanMember>::clear(void)` | 0x00562FF0 |
| 0x00567980 | `void std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture>>, std::_Select1st<std::pair<long const, CCou...` | 0x00562FF0 |
| 0x009D7430 | `void std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankF...` | 0x009D5A90, 0x009D7670, 0x009D7A90, 0x009D7B80, 0x009D7E50 |
| 0x009F7830 | `void std::_List_base<CVsyncCallbackTimer::CPendingQuery>::clear(void)` | 0x009F7330, 0x009F7AA0, 0x009F7CE0 |
| 0x00B903D0 | `void CEnginePrimitiveManagerOcclusionBase::RenderUntexturedStaticMeshPrimitive(C3DPrimitive2 *, CMatrix3x4 const &)` | 0x00B906C0, 0x00B90700, 0x00B90CD0 |
| 0x013B8388 | `CInputManager *GPInputManager` | 0x00651B04 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0041C700 _global -> CGraphicFrame, 0x004347D0 C2DVector -> C3DVector, 0x00517810 std::set<long,std::less<long>,std::allocator<long> > -> CStaticMapGenerationVisibiilityInfo::CMapDesc, 0x00566DC0 CRetailList_00566dc0 -> std::_List_base<CTCHeroOnlineScoreboard::CClanInfo, std::allocator<CTCHeroOnlineScoreboard::CClanInfo>>, 0x00569A80 CRetailTree_erase00569a80 -> std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>>, 0x00569DF0 _global -> std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>>, 0x0056A290 _global -> std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>>, 0x0056A320 CRetailTree_erase00569a80 -> std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>, std::_Select1st<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>>, 0x0056A5C0 CRetailTree_erase00569a80 -> std::map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString>>>>>>, 0x006622C0 _unattributed -> CThingCreatureBase, 0x006C4CE0 CIntelligentPointer<CThing> -> CPersistTraits<CIntelligentPointer<CThing>>, 0x00711D70 std::list -> CAnimateThing::CDelayedAnimation, 0x009BDFA0 _global -> std, 0x009D7670 _global -> std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *>>, 0x009D7A90 _global -> std::set<CBankFileAsyncData *, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *>>, 0x009D7B80 CRetailTree_erase009d7430 -> std::_Rb_tree<CBankFileAsyncData *, CBankFileAsyncData *, std::_Identity<CBankFileAsyncData *>, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *>>, 0x009D7E50 CRetailTree_erase009d7430 -> std::set<CBankFileAsyncData *, std::less<CBankFileAsyncData *>, std::allocator<CBankFileAsyncData *>>, 0x00A0A550 _unattributed -> _global, 0x00A0A610 _unattributed -> CMeshBankManager::CMeshDataBankInfo, 0x00A70130 _global -> std, 0x00A7DAD0 CThingComponentSet -> CSmallVector<CANavQuadTreeNode const *, 8>, 0x00A7DAF0 CThingComponentSet -> CSmallVector<CANavQuadTreeNode const *, 8>, 0x00B2FA40 CV_BanditTollScript -> CEnginePrimitiveOcclusionManager.

**Shared headers** (new switches `FABLE_RETAIL_.._ONE`, off by default).

| Header | Rows that read it, on any way |
|---|---|
| engine/CThingCreatureBase.h | 3,779 |
| engine/CJoystickPositionTracker.h | 78 |
| engine/CTCHeroOnlineScoreboard.h | 77 |
| engine/CInputManager.h | 55 |
| engine/CVsyncCallbackTimer.h | 36 |
| engine/CEnginePrimitiveOcclusionManager.h | 26 |
| engine/CMeshBankManager.h | 11 |

One line of HEAD changes: the size check in engine/CJoystickPositionTracker.h is pinned to its old line number (`FABLE_STATIC_ASSERT_AT(23, ..)`), so that the new lines above it change no other row.

**Tests.** 50 rows keep their old test (MODEL_TESTS.tsv: 31 change in names only, 19 have other classes round an unchanged function); 3 tests link their object and are respelled.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 12, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 58 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ` (home 0x0043CAC0) in 0x00643D0C, 0x00645099, 0x00646580, 0x0064AE80, 0x00651B04
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x00643D0C, 0x00645099, 0x00646580, 0x0064AE80, 0x00651B04
- On trial objects before the build: `retail.sh` 53 of 53 rows EQUAL, `exe.py` 53 of 53 equal, 0 other targets.
- EXPECTED_ADD.tsv: 15 of the 32 name moves are lines of this kit; with one wrong address in it the pre-check stops.

## 3. Open work

- A test on the row's own object for each of the 19 rows named on top.
- The seven unused copies outside the kit, named on top.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 57.
- Behaviour tests (`logs/kit_tests.log`): 57 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 57 rows pass, 0 stop.
- Call targets (step 4c): C_ONE_05: 430 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ONE_05: 57 rows read, 26 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 57 row objects, 0 clashes; 38 new self names, 173 identical pick-any copies elsewhere, 7 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ONE_05 renamed homes 37 call sites 43 groups to look at 1
- Local classes (`local_models.py`): 53 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 647 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the 7 unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.
- **Selection change (step 7d).** 19 homes, 0x0041C700, 0x004347D0, 0x00566DC0, 0x00569A80, 0x00569DF0, 0x0056A290, 0x0056A320, 0x0056A5C0, 0x0056A740, 0x009D7670, 0x009D7A90, 0x009D7B80, 0x009D7E50, 0x00A03870, 0x00A0A550, 0x00A0A610, 0x00A7DAD0, 0x00A7DAF0, 0x00A8D190, go from strong to pick-any: 1 deleting destructor, 13 template functions and members of class templates (0x00566DC0, 0x00569A80, 0x00569DF0, 0x0056A290, 0x0056A320, 0x0056A5C0, 0x009D7670, 0x009D7A90, 0x009D7B80, 0x009D7E50, 0x00A0A550, 0x00A7DAD0, 0x00A7DAF0), 5 with the reason in HOME_CHANGE.tsv (0x0041C700, 0x004347D0, 0x00A03870, 0x00A0A610, 0x00A8D190).
- Full gate, all steps, on this stage: GATES_PASS on 42345648a4 (`logs/land_check.log`).

## Landing

- Queue subject: land: 40 functions with several names or a stand-in name have one name each now (53 rows)
- Body: Names kit, 53 rows and 4 thin rows that include one of them. Every address that the kit names is called by one name in all rows. The names come from the PDBs; the STLport instances that no PDB has are named by their types and their order in the file, with a line in the table of descriptive names. Seven shared headers get declarations behind new switches that are off by default. No function changes its own bytes.
- A runs before the landing: `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py --write 0041c700:0041ac20`. The unused copy of `~CGraphicFrame` in 0x0041AC20 stands before its home 0x0041C700 in link_order.txt (line 600, home 639), so the linker would keep the copy. The other six copies of DIFFCOPY_OK.txt stand behind their homes.
