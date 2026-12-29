# C_NTEXT_10: names of the combined order: libvorbis and ImeUi functions compiled with /Gr, PKCStaticQueue, CSystemManager, CPhysicsMesh, CParticleSystem and other rows, 120 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **15 rows keep a test that only holds a copy of the function** (MODEL_TESTS.tsv). Such a test is no evidence for the row; writing tests that link these rows is open work. In all of them the object differs from HEAD's object only in the names of things it uses or in copies that nothing refers to.
- **The other 105 rows have a test that links the object of the row** or, for a row that only includes another row's file, the object of that file. See Tests.
- **31 rows change their compiler flags: `/Gr` is added.** 25 are libvorbis rows (info.c, psy.c, sharedbook.c, mapping0.c, res0.c, floor0.c, floor1.c, lsp.c), five are ImeUi.cpp and one is 0x00A98620, the twin of 0x00A98600. With /Gr the text of libvorbis stands as it was written, without `__stdcall` or `__cdecl` on its static functions.
- **Rows whose name at HEAD said something else than the function does** (the list below has all changes): 0x009F1730 `S::M` is `CGameEventPackageSet::GetPackage`, 0x00A98620 `Umove` is `std::vector<CCountedPointer<C3DGroup2> >::resize`, 0x00C4BF80 `HoverHornetQueen_GetNextCirclePoint_h` is `PKCStaticQueue<unsigned long>::OldestIndex`, 0x00C0A860 and 0x00C0A880 `CAnimateThing::SetAsFinished` are `SetLoopCount` and `SetInterruptable` of `LHA::CEventPlayOptions`, 0x00C6AC90 `CSoundMixer::MixBlockRamped` is `CSalBaseReverb::MixSourceMonoFade`.
- **Two shared headers change without a switch:** `HasInputFocus` in engine/CSystemManager.h and engine/CJoystickDX.h is `IsApplicationInputFocus` now, the name of 0x009A4FB0 in all three PDBs. Main accepted it. All other header changes are switches, off by default.
- **engine/CEngineLandscapeMap.h is not in the kit.** 0x00BF9290 and 0x00BF97A0 use its switch FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD (the record CPaletteEntry and the declaration of Load), which landed with C_NR402_3, word for word as this kit had it.
- **Descriptive names** (no source has the original one, lines in descriptive_names.tsv): 25 rows. The names of libvorbis and zlib functions come from the published sources and have no line.
  - `PKCStaticQueue<unsigned long>` for five rows and `PKCStaticQueue<SFileRequest>` for two: libpk has no PDB and no RTTI, the file name PKCStaticQueue.h stands in the trace texts of Push and Pop.
  - `SetLoopCount` 0x00C0A860 and `SetInterruptable` 0x00C0A880 of LHA::CEventPlayOptions: class and members stand in Ego_r.pdb, the method names do not.
  - `CInterpolatedFloat::ApplyGainToFrame` 0x00C3A7D0, `CBufferedRangeReader::Read` 0x00C3A9E0, `CString::FreeData` 0x00C0B900, the scalar deleting destructor of `CAudioParamBlock` 0x00C09830, the constructor of `CSoundEmitterLH::CActiveSound` 0x00AAB850.
  - `SalMixerSSE2::sse2MixFade` 0x00C5D1F0, the function name of the GameCODA SDK 2.10.
  - Ten instances of STLport functions and of CVectorMap, whose spelling no PDB has: 0x00B6C0D0 0x009B7870 0x00A54130 0x00A55670 0x00A5C510 0x00A6FC40 0x00A6FCB0 0x00AD5B50 0x00AE9F40 0x00BEDBB0. Their element types come from the callers, the callees or the PDB records.
- **`CParticleSystem::Clear` 0x00AF5890 is a best guess, not a proof.** Clear() stands in both PDBs. It is the member without parameters and result that fits the body best among those without a known address; EnterTimelineEnd() has no known address either.
- **`PKCStaticQueue`: the element type is `unsigned long`, not a struct.** Pop 0x00C4BEB0 returns the word in eax and has no hidden pointer for the result; with `struct SReadRequest { unsigned long }` it compiles to 210 bytes instead of 202. The landed rows 0x00C4B270 and 0x00C4B300 and HEAD's name of the table 0x012B8364 still say `PKCStaticQueue<SReadRequest>`. The constructor 0x00C4BE80 and the destructor 0x00C4BB00 have these two rows as callers, so they keep HEAD's text and have to be renamed together with them.
- **Rows of the order and rows of the kit.** The file list of the order has 104 files.
  - Left out: 0x00BFEED8, because its name `??_M` (the vector destructor iterator of the compiler) cannot be written in C++, and 0x00C057D0, because nothing in it is left to do, and 0x00C4BB00 and 0x00C4BE80 (above). 0x00B1B4D0 keeps HEAD's text too: it is the constructor of CEnginePrimitiveParticleDecalGroup (FableWin.pdb), which is inline in the shared header, so the row would change from a strong to a pick-any function, and home_change.py has no entry for that.
  - Added: 0x00AB6B10 and 0x00AB6DE0. The shared header engine/CJoystickDX.h that they read changes, and main asked for every such reader. They stand on engine/CInputManagerDX.h and engine/DirectInputDevice8.h now.
  - Added, because a row of the kit calls them or stands in the same file, and both must have one name: 0x00B6C0D0 0x00BEDFE0 0x00C8E2E0 0x00C8E580 0x00C94AE0 0x00CA1E50 0x00CA20A0 0x00CA2280 0x00CA2480 0x00CA26A0 0x00CB26B0, and 0x00AB78D0 `CJoystickDX::Update`, which called UpdateEvents 0x00AB6E40 and CJoystick::Update 0x009E41B0 under the made-up names h2 and h1.
  - Added: 0x01224600 and 0x012248B0. They read the two constants 0x012A1138 and 0x012A1140 that 0x01224830 reads, under made-up names; now the constants have one name in all three rows (see Open work).
  - Added, because a new name of the kit would have had a second strong definition in them: 0x00C9FE70 0x00C9FEA0 0x00CA00E0 0x00CA1790 (`ilog` is static in mapping0.c, res0.c and floor1.c, and each row has it static now) and 0x00CA36E0 (its caller stood under the name of floor0_inverse2, the row 0x00CA39C0).
- **0x01215E50 and 0x01215EF0 are exception funclets.** They have no symbol of their own in the object, so the trial of the kit gives no line for them. Their block was compared with Fable.exe from the row's address to the handler helper, bytes and call targets, and with the exception tables of Push 0x00C4BB20 and Pop 0x00C4BEB0 that lead to it: equal.
- **0x009A60D0 `CSystemManager::Uninitialise`: the table at 0x0138E074.** Its entries begin with a CCountedPointer<CBankFileAsyncData>; HEAD had the made-up class CSystemObject. FableWin.exe calls `?reset@?$CCountedPointer@VCBankFileAsyncData@@@@QAEXPAVCBankFileAsyncData@@@Z` at this place.
- **Table lines and tracker.**
  - One line was taken out of TABLE_CHANGES.tsv by hand, with main's yes: `add @ilog2@4 00c8db60`. `ilog2` 0x00C8DB60 is a static function of info.c, beside those of block.c 0x00C8F060 and floor1.c 0x00CA17A0. The binding table has one address per name, and HEAD has no line for 0x00C8DB60 either. The name of the row stands in SELF_SYMBOLS.tsv.
  - One line was added: `_c_dfDIJoystick` 0x012AE20C, the joystick data format of dinput8.lib that 0x00AB6B10 passes to SetDataFormat. The name stands in all three PDBs; the record has the 0x50 bytes and 44 objects of DIJOYSTATE.
  - The tracker moves 0x00C9EC20 from split_unknown to standin. `ilog` is the name in mapping0.c of libvorbis; the tracker counts every name with several addresses as shared, as it does for the landed statics 0x00C9FE70 and 0x00CA1790.
  - 0x00A55670, 0x00AE9F40 and 0x00BEDBB0 move from agree_std to agree_descriptive: they are STLport instances and have a line in descriptive_names.tsv now.
  - The object of 0x00BEDFE0 holds a copy of `iter_swap<pair<long, CCompositeSurfaceInfo>*>` that nothing in it uses. The copy check calls it different, because HEAD's table binds that name to 0x00BED690, which is `swap`; the kit deletes that line.
- **0x00C8E2E0 `_vorbis_unpack_books` includes the source of its caller 0x00C8E580** instead of a full copy of it, so vorbis_synthesis_headerin has one definition.
- **Bodies that stand in shared headers now, one for all instances.** The rows only instantiate them.
  - engine/CEdgeStipVertexArray.h, `Resize`: 0x00BFBE40 0x00BFBF40 0x00BFC040 0x00BFC140. HEAD had four copies in two wordings; `count < Count ? count : Count` gives Fable.exe's bytes in all four, the wording with `if` in the first one only.
  - libpk/PKCStaticQueue.h, `GetCount` 0x00C1AFB0 0x00C4BC00, `IsFull` 0x00C1AFC0 0x00C4BC10, `OldestIndex` 0x00C4BF80, `Push` 0x00C4BB20, `Pop` 0x00C4BEB0. The trace texts of Push and Pop name this file, lines 57 and 67. Push and Pop have a switch of their own: Pop returns the item by value, so with one switch the two rows for SFileRequest would need the complete record, which no shared header has.
  - stlport/fable_containers.h, `__unguarded_partition` and `iter_swap`: 0x00AE9F40 0x00BEDFE0. The bodies stand there at HEAD already, behind FABLE_RETAIL_STLP_SORT_INTERNALS; the kit does not change this header. Both rows call `swap` out of line (0x00AE9970, 0x00BED690), so each declares the specialization of `swap` for its element, as the landed row 0x00A40DF0 does.
- **Functions and attributes that the kit adds to a row.**
  - Two small inline functions with descriptive names. `ZeroVector` in 0x00B161A0 stands in the place of the local `C3DVector::Zero`; with the assignments written in place 7 bytes differ from Fable.exe. `IsRenderDataBusy` in 0x00B81450 was a member of the local CParticleSimulation; with the test written in place 10 bytes differ.
  - `noinline` on `PKCStaticQueue<T>::OldestIndex` in libpk/PKCStaticQueue.h, for MSVC only (Inline-budget line there; at HEAD it stood in 0x00C4BEB0): Fable.exe's Pop 0x00C4BEB0 calls 0x00C4BF80; without it VC7.1 expands the function there, Pop has 209 bytes instead of 202 and 96 bytes differ. The row 0x00C4BF80 is compiled from the same text and is equal.
  - `noinline` on `ilog` in 0x00C9EC20, 0x00C9FE70 and 0x00CA1790 and on `InitCompStringData` in 0x00CB27F0, all static: without it the bytes of the function are the same, but VC7.1 expands it in the caller written for the test, and the test would run that copy instead of the graded function.
  - A caller that is not graded, because a static function without a caller is not written to the object: `set_data_type_caller` 0x00C04F90, `vorbis_mapping0_ilog_caller` 0x00C9EC20, `vorbis_res0_ilog_caller` 0x00C9FE70, `vorbis_floor1_ilog_caller` 0x00CA1790, `fit_line_caller` 0x00CA2280, `vorbis_floor0_map_lazy_init_caller` 0x00CA36E0 (it was called floor0_inverse2), `ImeUi_SendControlKeys_caller` 0x00CB26B0, `ImeUi_InitCompStringData_caller` 0x00CB27F0.
- **Classes that a row writes for itself.** Each one that a shared header has was tried with it. In the rows of the first two lines the shared header gives Fable.exe's bytes and the row uses it now; in the others the class stays, with the names of the PDBs where there are any.

| Class | Row | Result of the try |
|---|---|---|
| CSystemManager, CTCShop, CThing, CDisplayManager, CParticleEmitterDatabase, CVectorMap, CGraphicDataBank, CDataInputStream, CAmbientScene, CTCSpecialAbilities, CString, CSoundEmitterLH, COptimisedPrimitive, STLport vector and pair | 0x0072AB40 0x00773B20 0x009A60D0 0x009A64B0 0x009BE800 0x00A55670 0x00AAB850 0x00AD8770 0x00AE8B50 0x00AE9F40 0x00BF9290 0x00BF97A0 0x00C36C70 0x00C4BB20 0x00C4BEB0 | equal, moved to the shared header |
| CInterpolatedFloat | 0x00C3A7D0 | libpk/CInstance.h has a flat class without the base CRampedParam and without GetValue and Update: it does not compile. The form of the landed neighbour 0x00C3A950 (CInterpolatedFloat derived from CRampedParam) is what the row has, and it is equal |
| CDisplayManager, IDirect3DSurface9, CPhysicsMesh, CVectorMap, CKeyPairCompareLess, CInputManagerDX, IDirectInput8W, IDirectInputDevice8W, CPSCOrbit, CPSCBase, CMatrix3x4, CEngineLandscapePatch, CWaterPatchMesh, CEngineWaterRenderer, CEngineTexturePalette, z_stream_s, the records of ImeUi.h, and of libpk/OggVorbisNativeTypes.h oggpack_buffer, vorbis_info, vorbis_comment, vorbis_dsp_state and vorbis_block | 0x009A60D0 0x009BE800 0x00A6CBC0 0x00A6FC40 0x00A6FCB0 0x00AB6B10 0x00AB6DE0 0x00B16D50 0x00BEDFE0 0x00BF38F0 0x00BF9290 0x00BF97A0 0x00C04F90 0x00CB2820 0x00C8DB80 0x00C8DBB0 0x00C8E120 0x00C8E200 0x00C8E580 0x00C8E6E0 0x00C8E790 0x00C9EC40 0x00C9ED80 0x00C9FEA0 0x00CA00E0 0x00CA36E0 0x00CA39C0 | equal, moved to the shared header (second round, 27 rows) |
| CLandscapeLayerMesh | 0x00BF38F0 | engine/CLandscapeLayerMesh.h is a flat record without the virtual destructor and without DeleteForegroundVertexBuffer: the row does not compile with it |
| CScratchBuffer, SRegisteredEntry | 0x009A60D0 | no shared header has them under these names (see Open work) |
| internal_state, ct_data_s, tree_desc_s of zlib | 0x00C04F90 | no shared header has them |
| DIDEVICEINSTANCEW, DIPROPRANGE | 0x00AB6B10 | no shared header has them |
| WNDCLASSEXW | 0x009A64B0 | no shared header has it |
| HWND__, HKL__ | 0x00CB26B0 0x00CB2710 0x00CB2D90 | no shared header has them |
| codec_setup_info | 0x00C8E120 0x00C8E580 0x00C8E6E0 0x00C9ED80 0x00CA00E0 0x00CA36E0 | only engine/Vorbis.h has it, which is for C (it has a member with the name class); these rows are compiled as C++ |
| ogg_packet | 0x00C8E580 0x00C8E790 | the same |
| vorbis_info_mode, vorbis_info_mapping0, vorbis_info_psy_global, bitrate_manager_info, the highlevel records | 0x00C8E580 0x00C9EC40 0x00C9ED80 0x00CA00E0 | the same |
| vorbis_info_psy, vorbis_info_residue0, lsfit_acc, the records of the function tables | 0x00C94AE0 0x00C9ED80 0x00C9FEA0 0x00CA00E0 0x00CA20A0 0x00CA2280 0x00CA26C0 | no shared header has them |

## 1. What changes

120 rows. 72 functions take another name; the others keep theirs and only call by better names. Shared headers: 21 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NTEXT_10.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009A6B90 | `void CClass_009a6b90::FreeSelf_009a6b90(void)` | `void CCountedPointer<CDebugManager>::DeleteData(void *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009A6EE0 | `void CCountedPointer_009a6b90::Reset(void *)` | `void CCountedPointer<CDebugManager>::Reset(CDebugManager *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009B7870 | `PairULongDefClassInfo * __copy_backward(PairULongDefClassInfo *, PairULongDefClassInfo ...` | `std::pair<unsigned long, CDefinitionManager::CDefClassInfo> * std::__copy_backward<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, std::pair<unsigned lo...` | descriptive: best-evidence:template of STLport 4.6.2 + element |
| 0x009BE800 | `char CDisplayManager_IsSupportingCompressedTextures(CDisplayManager *)` | `bool CDisplayManager::IsSupportingCompressedTextures(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F1730 | `char * S::M(int)` | `CGameEventPackage const * CGameEventPackageSet::GetPackage(unsigned long) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A4B200 | `void CASuspendableProcess_TerminateProcess(CASuspendableProcess *)` | `void CASuspendableProcess::TerminateProcess(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A54130 | `std::list_T_00a54130::~list_T_00a54130(void)` | `std::_List_base<CIntelligentPointer<C3DAnimation2>>::~_List_base<CIntelligentPointer<C3DAnimation2>>(void)` | descriptive: best-evidence:callee |
| 0x00A544C0 | `std::list_T_00a544c0::~list_T_00a544c0(void)` | `std::list<CIntelligentPointer<C3DAnimation2>>::~list<CIntelligentPointer<C3DAnimation2>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A55670 | `void std::vector<C3DAnimationSequenceData::C3DVectorWord>::resize(unsigned int, C3DAnim...` | `void std::vector<C3DAnimationSequenceData::C3DVectorWord>::resize(unsigned int, C3DAnimationSequenceData::C3DVectorWord const &)` | descriptive: best-evidence:template of STLport 4.6.2 + element |
| 0x00A5C300 | `void NVectorMath::GFClear4DVectors(C4DVector *, unsigned long, C4DVector const *)` | `void NVectorMath::GFClear4DVectors(C4DVector *, unsigned long, C4DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A5C510 | `C4DVector * std::fill_n<C4DVector *, unsigned int, C4DVector>(C4DVector *, unsigned int...` | `C4DVector * std::fill_n<C4DVector *, unsigned long, C4DVector>(C4DVector *, unsigned long, C4DVector const &)` | descriptive: one-source:caller-binding |
| 0x00A6FC40 | `std::pair<CCharString, C3DMeshVolume> * CVectorMap<CCharString, C3DMeshVolume, CKeyPair...` | `std::pair<CCharString, C3DMeshVolume> const * CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume>>::LowerBound(CCharString const &) ...` | descriptive: one-source:caller-binding |
| 0x00A6FCB0 | `std::pair<CCharString, C3DMeshVolume> * CVectorMap<CCharString, C3DMeshVolume, CKeyPair...` | `std::pair<CCharString, C3DMeshVolume> const * CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume>>::UpperBound(CCharString const &) ...` | descriptive: one-source:caller-binding |
| 0x00A73CE0 | `unsigned char C_00a73ce0::M(void)` | `bool CPhysicsMesh::HasNavigationLineListInfo(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A76240 | `CNavBlockedQuadTreeNode_Retail & CNavBlockedQuadTreeNode_Retail::operator=(CNavBlockedQ...` | `CNavBlockedQuadTreeNode const & CNavBlockedQuadTreeNode::operator=(CNavBlockedQuadTreeNode const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A98620 | `int * Umove(Vec *, int, int *)` | `void std::vector<CCountedPointer<C3DGroup2>>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AAB850 | `CSoundEmitterLH::CActiveSound::CActiveSound(void *, void *, void *, void *, bool, bool)` | `CSoundEmitterLH::CActiveSound::CActiveSound(long, CASoundBank &, long, float, bool, bool)` | descriptive: style |
| 0x00AD5B50 | `void __insertion_sort(SKeyPair8 *, SKeyPair8 *, bool (__fastcall *)(SKeyPair8 const &, ...` | `void std::__insertion_sort<QuadricOptimiserInternals::COptimisedVertex::CGroup *, bool (__fastcall *)(QuadricOptimiserInternals::COptimisedVertex::CGroup const &, Quad...` | descriptive: best-evidence:template of STLport 4.6.2 + callee |
| 0x00AD8770 | `void * COptimisedPrimitive::ScalarDeletingDestructor(unsigned int)` | `void * QuadricOptimiserInternals::COptimisedPrimitive::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x00AF3D90 | `long C00af3d90::M(void)` | `CMatrix3x4 const & NParticleEngine::CParticleSystem::PeekEmitterEndTransform(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF3DA0 | `long C00af3da0::M(void)` | `CMatrix3x4 const & NParticleEngine::CParticleSystem::PeekEmitterInverseTransform(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF5870 | `void CParticleSystem::Kill(void)` | `void NParticleEngine::CParticleSystem::Kill(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AF5890 | `void Close(S *)` | `void NParticleEngine::CParticleSystem::Clear(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B161A0 | `void COrbitState::Initialise(COrbitSettings const &, unsigned long *)` | `void NParticleEngine::CPSCOrbit::COrbitState::Initialise(NParticleEngine::CPSCOrbit::COrbitSettings const &, unsigned long *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B2FAC0 | `int fn_00b2fac0(void *, int, OF *)` | `long CEnginePrimitiveOcclusionManager::GetOccludedFrames(CEnginePrimitiveOcclusionInfo &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6C0D0 | `CSubPatchSorterEntry * std::vector<CSubPatchSorterEntry>::erase(CSubPatchSorterEntry *,...` | `CEngineLandscapeRenderer::CSubPatchSorterEntry * std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::erase(CEngineLandscapeRenderer::CSubPatchSorterEntry *, C...` | descriptive: one-source:stlport-member |
| 0x00B6CC90 | `void std::vector<CSubPatchSorterEntry>::resize(unsigned int)` | `void std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BF97A0 | `void std::vector<CEngineTexturePalette::CPaletteEntry>::resize(unsigned int)` | `void std::vector<CEngineTexturePalette::CPaletteEntry>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BFBE40 | `bool EdgeArray_CVertex::Resize(int, CMovableResource *)` | `bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CVertex>::Resize(long, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BFBF40 | `bool EdgeArray_CFanBaseVertex::Resize(int, CMovableResource *)` | `bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CFanBaseVertex>::Resize(long, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BFC040 | `bool EdgeArray_CWaterVertex::Resize(int, CMovableResource *)` | `bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterVertex>::Resize(long, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BFC140 | `bool EdgeArray_CWaterFanBaseVertex::Resize(int, CMovableResource *)` | `bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>::Resize(long, CMovableResource *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00C04F90 | `@set_data_type@4` | `_set_data_type` | zlib-1.2.1, trees.c: _set_data_type |
| 0x00C09830 | `void * T::ScalarDeletingDestructor_00c09830(unsigned int)` | `void * CAudioParamBlock::`scalar deleting dtor'(unsigned int)` | descriptive: best-evidence:body |
| 0x00C0A860 | `void CAnimateThing_SetAsFinished(CAnimateThing *, int, void *)` | `void LHA::CEventPlayOptions::SetLoopCount(int)` | descriptive: best-evidence:pdb-type-record |
| 0x00C0A880 | `void CAnimateThing_SetAsFinished(CAnimateThing *, int, bool)` | `void LHA::CEventPlayOptions::SetInterruptable(bool)` | descriptive: best-evidence:pdb-type-record |
| 0x00C0B900 | `void OperatorDelete_thunk_00c0b900(void *)` | `void CString::FreeData(CStringData *)` | descriptive: style |
| 0x00C1AFB0 | `int T::GetIntMember_00c1afb0(void)` | `unsigned long PKCStaticQueue<SFileRequest>::GetCount(void)` | descriptive: style |
| 0x00C1AFC0 | `int T::CompareMembersGreaterEqual_00c1afc0(void)` | `long PKCStaticQueue<SFileRequest>::IsFull(void)` | descriptive: style |
| 0x00C3A7D0 | `void CRampedParam::ApplyGainToFrame(CCodaFrame &, unsigned long)` | `void CInterpolatedFloat::ApplyGainToFrame(CCodaFrame &, unsigned long)` | descriptive: style |
| 0x00C3A9E0 | `long CReaderBase_00c4b300::Read(void *, unsigned long)` | `long CBufferedRangeReader::Read(void *, long)` | descriptive: style |
| 0x00C4BB20 | `void PKCStaticQueue<CUnprovenStaticQueueWord_00C4BB20>::Put(CUnprovenStaticQueueWord_00...` | `long PKCStaticQueue<unsigned long>::Push(unsigned long const *)` | descriptive: style |
| 0x00C4BC00 | `int T::GetIntMember_00c4bc00(void)` | `unsigned long PKCStaticQueue<unsigned long>::GetCount(void)` | descriptive: style |
| 0x00C4BC10 | `int T::CompareMembersGreaterEqual_00c4bc10(void)` | `long PKCStaticQueue<unsigned long>::IsFull(void)` | descriptive: style |
| 0x00C4BEB0 | `CUnprovenStaticQueueWord_00C4BB20 PKCStaticQueue<CUnprovenStaticQueueWord_00C4BB20>::Ta...` | `unsigned long PKCStaticQueue<unsigned long>::Pop(void)` | descriptive: style |
| 0x00C4BF80 | `long HoverHornetQueen_GetNextCirclePoint_h(CAIStateGroup_HoverHornetQueen *, int)` | `int PKCStaticQueue<unsigned long>::OldestIndex(void)` | descriptive: style |
| 0x00C5D1F0 | `void Row00c5d1f0::ScaleAccumulate16Ramp(short const *, unsigned long, long *, short, sh...` | `void SalMixerSSE2::sse2MixFade(short const *, unsigned long, long *, short, short)` | descriptive: one-source:gamecoda-sdk |
| 0x00C6AC90 | `void CSoundMixer::MixBlockRamped(short const *, short, short)` | `void CSalBaseReverb::MixSourceMonoFade(short const *, unsigned short, short)` | descriptive, line of HEAD: one-source:GameCODA |
| 0x00C8DB80 | `__v_writestring` | `@_v_writestring@12` | libvorbis-1.0.1, lib/info.c: @_v_writestring@12 |
| 0x00C8DBB0 | `__v_readstring` | `@_v_readstring@12` | libvorbis-1.0.1, lib/info.c: @_v_readstring@12 |
| 0x00C8E120 | `__vorbis_unpack_info` | `@_vorbis_unpack_info@8` | libvorbis-1.0.1, lib/info.c: @_vorbis_unpack_info@8 |
| 0x00C8E200 | `__vorbis_unpack_comment@8` | `@_vorbis_unpack_comment@8` | libvorbis-1.0.1, lib/info.c: @_vorbis_unpack_comment@8 |
| 0x00C8E2E0 | `__vorbis_unpack_books@8` | `@_vorbis_unpack_books@8` | libvorbis-1.0.1, lib/info.c: @_vorbis_unpack_books@8 |
| 0x00C8E6E0 | `__vorbis_pack_info` | `@_vorbis_pack_info@8` | libvorbis-1.0.1, lib/info.c: @_vorbis_pack_info@8 |
| 0x00C8E790 | `__vorbis_pack_comment@8` | `@_vorbis_pack_comment@8` | libvorbis-1.0.1, lib/info.c: @_vorbis_pack_comment@8 |
| 0x00C918C0 | `_min_curve` | `@min_curve@8` | libvorbis 1.0.1 lib/psy.c: min_curve |
| 0x00C91980 | `_max_curve` | `@max_curve@8` | libvorbis 1.0.1 lib/psy.c: max_curve |
| 0x00C942B0 | `_precomputed_couple_point@20` | `@precomputed_couple_point@20` | libvorbis 1.0.1 lib/psy.c: precomputed_couple_point |
| 0x00C954F0 | `_bitreverse` | `@bitreverse@4` | libvorbis 1.0.1 lib/sharedbook.c: bitreverse |
| 0x00C9EC20 | `@ilog2@4` | `@ilog@4` | libvorbis-1.0.1, lib/mapping0.c: @ilog@4 |
| 0x00CA1E00 | `_render_point@20` | `@render_point@20` | libvorbis 1.0.1 lib/floor1.c: render_point |
| 0x00CA1E50 | `_vorbis_dBquant` | `@vorbis_dBquant@4` | libvorbis 1.0.1 lib/floor1.c: vorbis_dBquant |
| 0x00CA2010 | `_render_line0@20` | `@render_line0@20` | libvorbis 1.0.1 lib/floor1.c: render_line0 |
| 0x00CA20A0 | `_accumulate_fit@28` | `@accumulate_fit@28` | libvorbis 1.0.1 lib/floor1.c: accumulate_fit |
| 0x00CA2280 | `_fit_line@16` | `@fit_line@16` | libvorbis 1.0.1 lib/floor1.c: fit_line |
| 0x00CA2480 | `_inspect_error@28` | `@inspect_error@28` | libvorbis 1.0.1 lib/floor1.c: inspect_error |
| 0x00CA26A0 | `_post_Y` | `@post_Y@12` | libvorbis 1.0.1 lib/floor1.c: post_Y |
| 0x00CA3A40 | `_cheby` | `@cheby@8` | libvorbis 1.0.1 lib/lsp.c: cheby |
| 0x00CB2710 | `void CancelCompString(HWND__*, bool, int)` | `void CancelCompString(HWND__*, bool, int)` | static function of ImeUi.cpp; the name CancelCompString stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |
| 0x00CB27F0 | `void InitCompStringData(void)` | `void InitCompStringData(void)` | static function of ImeUi.cpp; the name InitCompStringData stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |
| 0x00CB2820 | `void DrawCaret(unsigned long, unsigned long, unsigned long)` | `void DrawCaret(unsigned long, unsigned long, unsigned long)` | static function of ImeUi.cpp; the name DrawCaret stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |
| 0x00CB2D90 | `void SetSupportLevel(unsigned long)` | `void SetSupportLevel(unsigned long)` | static function of ImeUi.cpp; the name SetSupportLevel stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x009A4FB0 | `bool CSystemManager::IsApplicationInputFocus(void)` | 0x00AB6E40 |
| 0x009A5B60 | `long CSystemManager::WinProcedure(HWND__*, unsigned int, unsigned int, long)` | 0x009A64B0 |
| 0x009D68A0 | `void CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData> &)` | 0x00BF38F0 |
| 0x009E41B0 | `void CJoystick::Update(void)` | 0x00AB78D0 |
| 0x009F1760 | `void CGameEvent::AddData(long, void const *)` | 0x00773B20 |
| 0x00A37940 | `std::list<CClass *> & std::list<CClass *>::operator=(std::list<CClass *> const &)` | 0x00A37BE0 |
| 0x00A53300 | `void std::_List_base<CIntelligentPointer<C3DAnimation2>>::clear(void)` | 0x00A54130, 0x00A544C0 |
| 0x00A552B0 | `void std::vector<C3DAnimationSequenceData::C3DVectorWord>::_M_fill_insert(C3DAnimationSequenceData::C3DVectorWord *, ...` | 0x00A55670 |
| 0x00A985A0 | `void std::vector<CCountedPointer<C3DGroup2>>::resize(unsigned int, CCountedPointer<C3DGroup2> const &)` | 0x00A98620 |
| 0x00AB6E40 | `bool CJoystickDX::UpdateEvents(void)` | 0x00AB78D0 |
| 0x00AD4880 | `void std::__linear_insert<QuadricOptimiserInternals::COptimisedVertex::CGroup *, QuadricOptimiserInternals::COptimise...` | 0x00AD5B50 |
| 0x00AD84D0 | `QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive(void)` | 0x00AD8770 |
| 0x00AE9970 | `void std::swap<std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter>>>(std::pair<long, CCountedPointer<N...` | 0x00AE9F40 |
| 0x00AE9CB0 | `std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter>> * std::__copy<std::pair<long, CCountedPointer<NPa...` | 0x00AE8B50 |
| 0x00AF56E0 | `void NParticleEngine::CParticleSystem::DeleteAllParticles(void)` | 0x00AF5870, 0x00AF5890 |
| 0x00AF5770 | `void NParticleEngine::CParticleSystem::DeleteAllDecals(void)` | 0x00AF5870, 0x00AF5890 |
| 0x00B16410 | `void NParticleEngine::CPSCOrbit::COrbitState::Update(NParticleEngine::CPSCOrbit::COrbitSettings const &, CMatrix3x4 &...` | 0x00B16D50 |
| 0x00B2F8E0 | `void CEnginePrimitiveOcclusionManager::CheckVisibilityResult(CEnginePrimitiveOcclusionInfo &)` | 0x00B2FAC0 |
| 0x00B6C840 | `void std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::_M_fill_insert(CEngineLandscapeRenderer::CSubPatchS...` | 0x00B6CC90 |
| 0x00B835D0 | `CCountedPointer<CParticleSimulation> * std::vector<CCountedPointer<CParticleSimulation>>::erase(CCountedPointer<CPart...` | 0x00B81450 |
| 0x00BED690 | `void std::swap<std::pair<long, CCompositeSurfaceInfo>>(std::pair<long, CCompositeSurfaceInfo> &, std::pair<long, CCom...` | 0x00BEDFE0 |
| 0x00BF9420 | `CEngineTexturePalette::CPaletteEntry * std::vector<CEngineTexturePalette::CPaletteEntry>::erase(CEngineTexturePalette...` | 0x00BF97A0 |
| 0x00BF95D0 | `void std::vector<CEngineTexturePalette::CPaletteEntry>::_M_fill_insert(CEngineTexturePalette::CPaletteEntry *, unsign...` | 0x00BF97A0 |
| 0x00C0A9A0 | `CAudioParamBlock::~CAudioParamBlock(void)` | 0x00C09830 |
| 0x00C3A9C0 | `void CBufferedRangeReader::Reset(void)` | 0x00C3A9E0 |
| 0x00C463C0 | `C2DVector const * CRegionSnapshot::GetCellOffset(unsigned long) const` | 0x00C36C70 |
| 0x00C4B890 | `bool PKCBufferedReader::ReadBlock(void *, unsigned long)` | 0x00C3A9E0 |
| 0x00CA36E0 | `@floor0_map_lazy_init@12` | 0x00CA39C0 |
| 0x01215E58 | `__ehhandler$?Push@?$PKCStaticQueue@K@@UAEJPBK@Z` | 0x00C4BB20 |
| 0x01215EF8 | `__ehhandler$?Pop@?$PKCStaticQueue@K@@UAEKXZ` | 0x00C4BEB0 |
| 0x012A1138 | `__real@464b2000` | 0x01224600, 0x01224830, 0x012248B0 |
| 0x012A1140 | `__real@3fde28c760000000` | 0x01224600, 0x01224830, 0x012248B0 |
| 0x0138306C | `long CTCSummonSpell::CurrentCreatureGlobalDefNum` | 0x0072AB40 |
| 0x013A3948 | `_FLOOR1_fromdB_INV_LOOKUP` | 0x00C942B0 |
| 0x013CAA28 | `CCountedPointer<CDriveManager> CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass` | 0x009A60D0 |
| 0x013CAA2C | `CCountedPointer<CDriveManager> CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass` | 0x009A60D0 |
| 0x0143782C | `_CLOUD_MAX_XY_DIAMETER` | 0x01224830 |
| 0x0143BAC4 | `CSimpleMemoryPool *CEngineSubPrimitiveBase::MemoryPool` | 0x00B84470 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00C8DB60 - -> /O2 /Oy /W3 /Gr, 0x00C8DB80 - -> /O2 /Oy /W3 /Gr, 0x00C8DBB0 - -> /O2 /Oy /W3 /Gr, 0x00C8E120 - -> /O2 /Oy /W3 /Gr, 0x00C8E200 - -> /O2 /Oy /W3 /Gr, 0x00C8E6E0 - -> /O2 /Oy /W3 /Gr, 0x00C8E790 /O2 /Oy /W3 /GS -> /O2 /Oy /W3 /Gr /GS, 0x00C8EA70 /O2 /Oy /W3 /GS -> /O2 /Oy /W3 /Gr /GS, 0x00C918C0 - -> /O2 /Oy /W3 /Gr, 0x00C91980 - -> /O2 /Oy /W3 /Gr, 0x00C942B0 - -> /O2 /Oy /W3 /Gr, 0x00C954F0 - -> /O2 /Oy /W3 /Gr, 0x00CA1E00 - -> /O2 /Oy /W3 /Gr, 0x00CA2010 - -> /O2 /Oy /W3 /Gr, 0x00CA26C0 - -> /O2 /Oy /W3 /Gr, 0x00CA39C0 - -> /O2 /Oy /W3 /Gr, 0x00CA3A40 - -> /O2 /Oy /W3 /Gr, 0x00CB2710 - -> /O2 /Oy /W3 /Gr, 0x00CB27F0 - -> /O2 /Oy /W3 /Gr, 0x00CB2820 - -> /O2 /Oy /W3 /Gr, 0x00CB2D90 - -> /O2 /Oy /W3 /Gr, 0x00A98620 - -> /O2 /Oy /W3 /Gr, 0x00CA1E50 - -> /O2 /Oy /W3 /Gr, 0x00CA20A0 - -> /O2 /Oy /W3 /Gr, 0x00CA2280 - -> /O2 /Oy /W3 /Gr, 0x00CA2480 - -> /O2 /Oy /W3 /Gr, 0x00CA26A0 - -> /O2 /Oy /W3 /Gr, 0x00CB26B0 - -> /O2 /Oy /W3 /Gr, 0x00C9EC20 - -> /O2 /Oy /W3 /Gr, 0x00C9FE70 - -> /O2 /Oy /W3 /Gr, 0x00CA1790 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** Rows were landed with helper names, with classes of their own or with a calling convention written by hand, so that a caller and the function it calls did not have one name. The kit has 120 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231710 | `CBaseClass` | 1 | 1 | 0 | 1 | 0 | 0x00BED690 0x00BEDBB0 |
| 0x012A8154 | `CCompositeSurfaceInfo` | 1 | 1 | 0, 1 | 1 | 0 | 0x00BED690 0x00BEDBB0 |
| 0x012B4034 | `CCodaPlayback` | 8 | 8 | 4 | 8 | 0 | 0x00C27AF0 |

**Renamed homes.** 72 homes change their name; 28 more keep theirs and get their first line in self_symbols.tsv ("the same" in the list). 32 of the new names are in the PDBs. Not in this spelling in a PDB: 0x009B7870 0x00A54130 0x00A55670 0x00A5C510 0x00A6FC40 0x00A6FCB0 0x00AAB850 0x00AD5B50 0x00AE9F40 0x00B6C0D0 0x00BEDBB0 0x00C04F90 0x00C0A860 0x00C0A880 0x00C0B900 0x00C1AFB0 0x00C1AFC0 0x00C36C70 0x00C3A7D0 0x00C3A9E0 0x00C4BB20 0x00C4BC00 0x00C4BC10 0x00C4BEB0 0x00C4BF80 0x00C5D1F0 0x00C6AC90 0x00C8DB60 0x00C8DB80 0x00C8DBB0 0x00C8E120 0x00C8E200 0x00C8E2E0 0x00C8E580 0x00C8E6E0 0x00C8E790 0x00C8EA70 0x00C918C0 0x00C91980 0x00C942B0 0x00C94AE0 0x00C954F0 0x00C9EC20 0x00C9EC40 0x00C9ED80 0x00C9FE70 0x00C9FEA0 0x00CA00E0 0x00CA1790 0x00CA1E00 0x00CA1E50 0x00CA2010 0x00CA20A0 0x00CA2280 0x00CA2480 0x00CA26A0 0x00CA26C0 0x00CA39C0 0x00CA3A40 0x00CA4160 0x00CB2710 0x00CB27F0 0x00CB2820 0x00CB2D90 0x01224600 0x01224830 0x012248B0; the reason is given below. The PDBs have no line for the deleting destructor 0x00C09830 either. Its class name CAudioParamBlock is descriptive: the class has no RTTI and no table, and the function is not virtual (`??_G...@@QAEPAXI@Z`). The name follows the landed ~CAudioParamBlock 0x00C0A9A0 that it calls.

| Row | Name before | Name now |
|---|---|---|
| 0x009A6B90 | `?FreeSelf_009a6b90@CClass_009a6b90@@QAEXXZ` | `?DeleteData@?$CCountedPointer@VCDebugManager@@@@SIXPAX@Z` |
| 0x009A6EE0 | `?Reset@CCountedPointer_009a6b90@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCDebugManager@@@@QAEXPAVCDebugManager@@@Z` |
| 0x009B7870 | `?__copy_backward@@YIPAUPairULongDefClassInfo@@PAU1@00ABUrandom_access_iterator_tag@@PAJ@Z` | `??$__copy_backward@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@PAU12@H@std@@YIPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x009BE800 | `?CDisplayManager_IsSupportingCompressedTextures@@YIDPAVCDisplayManager@@@Z` | `?IsSupportingCompressedTextures@CDisplayManager@@QAE_NXZ` |
| 0x009F1730 | `?M@S@@QAEPADH@Z` | `?GetPackage@CGameEventPackageSet@@QBEPBVCGameEventPackage@@K@Z` |
| 0x00A4B200 | `?CASuspendableProcess_TerminateProcess@@YIXPAVCASuspendableProcess@@@Z` | `?TerminateProcess@CASuspendableProcess@@QAEXXZ` |
| 0x00A54130 | `??1list_T_00a54130@std@@QAE@XZ` | `??1?$_List_base@V?$CIntelligentPointer@VC3DAnimation2@@@@V?$allocator@V?$CIntelligentPointer@VC3DAnimation2@@@@@std@@@std@@QAE@XZ` |
| 0x00A544C0 | `??1list_T_00a544c0@std@@QAE@XZ` | `??1?$list@V?$CIntelligentPointer@VC3DAnimation2@@@@V?$allocator@V?$CIntelligentPointer@VC3DAnimation2@@@@@std@@@std@@QAE@XZ` |
| 0x00A55670 | `?resize@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@@std@@QAEXIABVC3DVectorWord@C3DAnimationSequenceData@@@Z` | `?resize@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@QAEXIABVC3DVectorWord@C3DAnimationSequenceData@@@Z` |
| 0x00A5C300 | `?GFClear4DVectors@NVectorMath@@YAXPAVC4DVector@@KPBV2@@Z` | `?GFClear4DVectors@NVectorMath@@YAXPAVC4DVector@@KABV2@@Z` |
| 0x00A5C510 | `??$fill_n@PAVC4DVector@@IV1@@std@@YIPAVC4DVector@@PAV1@IABV1@@Z` | `??$fill_n@PAVC4DVector@@KV1@@std@@YIPAVC4DVector@@PAV1@KABV1@@Z` |
| 0x00A6CA20 | the same | `?IsInContainmentVolume@CPhysicsMesh@@QBE_NABVCCharString@@ABVC3DVector@@M@Z` |
| 0x00A6CA80 | the same | `?PeekRoughProportionOfSphereContained@CPhysicsMesh@@QBEMABVCCharString@@ABVC3DVector@@M@Z` |
| 0x00A6CBC0 | the same | `?HasContainmentVolume@CPhysicsMesh@@QBE_NABVCCharString@@@Z` |
| 0x00A6FC40 | `?LowerBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QAEPAU?$pair@VCCharString@@VC3DMeshVolume@@@std@@ABVCCharString@@@Z` | `?LowerBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QBEPBU?$pair@VCCharString@@VC3DMeshVolume@@@std@@ABVCCharString@@@Z` |
| 0x00A6FCB0 | `?UpperBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QAEPAU?$pair@VCCharString@@VC3DMeshVolume@@@std@@ABVCCharString@@@Z` | `?UpperBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QBEPBU?$pair@VCCharString@@VC3DMeshVolume@@@std@@ABVCCharString@@@Z` |
| 0x00A73CE0 | `?M@C_00a73ce0@@QAEEXZ` | `?HasNavigationLineListInfo@CPhysicsMesh@@QBE_NXZ` |
| 0x00A76240 | `??4CNavBlockedQuadTreeNode_Retail@@QAEAAU0@ABU0@@Z` | `??4CNavBlockedQuadTreeNode@@QAEABV0@ABV0@@Z` |
| 0x00A98620 | `?Umove@@YIPAHPAUVec@@HPAH@Z` | `?resize@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@QAEXI@Z` |
| 0x00AAB850 | `??0CActiveSound@CSoundEmitterLH@@QAE@PAX000_N1@Z` | `??0CActiveSound@CSoundEmitterLH@@QAE@JAAVCASoundBank@@JM_N1@Z` |
| 0x00AB6E40 | the same | `?UpdateEvents@CJoystickDX@@IAE_NXZ` |
| 0x00AD5B50 | `?__insertion_sort@@YIXPAUSKeyPair8@@0P6I_NABU1@1@Z@Z` | `??$__insertion_sort@PAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@P6I_NABV123@0@Z@std@@YIXPAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@0P6I_NABV123@1@Z@Z` |
| 0x00AD8770 | `?ScalarDeletingDestructor@COptimisedPrimitive@@QAEPAXI@Z` | `??_GCOptimisedPrimitive@QuadricOptimiserInternals@@QAEPAXI@Z` |
| 0x00AE8B50 | the same | `?DeleteEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEXJ@Z` |
| 0x00AE9F40 | the same | `??$__unguarded_partition@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z` |
| 0x00AF22C0 | the same | `?GetInverseSystemTransform@CParticleSystem@NParticleEngine@@QBEXAAVCMatrix3x4@@@Z` |
| 0x00AF3D90 | `?M@C00af3d90@@QAEJXZ` | `?PeekEmitterEndTransform@CParticleSystem@NParticleEngine@@ABEABVCMatrix3x4@@XZ` |
| 0x00AF3DA0 | `?M@C00af3da0@@QAEJXZ` | `?PeekEmitterInverseTransform@CParticleSystem@NParticleEngine@@ABEABVCMatrix3x4@@XZ` |
| 0x00AF5870 | `?Kill@CParticleSystem@@QAEXXZ` | `?Kill@CParticleSystem@NParticleEngine@@QAEXXZ` |
| 0x00AF5890 | `?Close@@YIXPAUS@@@Z` | `?Clear@CParticleSystem@NParticleEngine@@QAEXXZ` |
| 0x00B05B10 | the same | `?GetSystemEndTransform@CParticleSystem@NParticleEngine@@QBEXAAVCMatrix3x4@@@Z` |
| 0x00B161A0 | `?Initialise@COrbitState@@QAEXABUCOrbitSettings@@PAK@Z` | `?Initialise@COrbitState@CPSCOrbit@NParticleEngine@@QAEXABVCOrbitSettings@23@PAK@Z` |
| 0x00B2FAC0 | `?fn_00b2fac0@@YIHPAXHPAUOF@@@Z` | `?GetOccludedFrames@CEnginePrimitiveOcclusionManager@@QAEJAAVCEnginePrimitiveOcclusionInfo@@@Z` |
| 0x00B6C0D0 | `?erase@?$vector@UCSubPatchSorterEntry@@V?$allocator@UCSubPatchSorterEntry@@@std@@@std@@QAEPAUCSubPatchSorterEntry@@PAU3@0@Z` | `?erase@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@@std@@@std@@QAEPAUCSubPatchSorterEntry@CEngineLandscapeRenderer@@PAU34@0@Z` |
| 0x00B6CC90 | `?resize@?$vector@UCSubPatchSorterEntry@@V?$allocator@UCSubPatchSorterEntry@@@std@@@std@@QAEXI@Z` | `?resize@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@@std@@@std@@QAEXI@Z` |
| 0x00B81450 | the same | `?ClearStaticParticleSims@CEngineClothSimulationMeshBase@@SIXXZ` |
| 0x00BEDBB0 | the same | `??$__uninitialized_fill_n@PAU?$pair@JVCCompositeSurfaceInfo@@@std@@IU12@@std@@YIPAU?$pair@JVCCompositeSurfaceInfo@@@0@PAU10@IABU10@ABU__false_type@0@@Z` |
| 0x00BF38F0 | the same | `?Clear@CEngineLandscapePatch@@QAEXXZ` |
| 0x00BF97A0 | `?resize@?$vector@UCPaletteEntry@CEngineTexturePalette@@@std@@QAEXI@Z` | `?resize@?$vector@UCPaletteEntry@CEngineTexturePalette@@V?$allocator@UCPaletteEntry@CEngineTexturePalette@@@std@@@std@@QAEXI@Z` |
| 0x00BFBE40 | `?Resize@EdgeArray_CVertex@@QAE_NHPAVCMovableResource@@@Z` | `?Resize@?$CEdgeStipVertexArray@UCVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z` |
| 0x00BFBF40 | `?Resize@EdgeArray_CFanBaseVertex@@QAE_NHPAVCMovableResource@@@Z` | `?Resize@?$CEdgeStipVertexArray@UCFanBaseVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z` |
| 0x00BFC040 | `?Resize@EdgeArray_CWaterVertex@@QAE_NHPAVCMovableResource@@@Z` | `?Resize@?$CEdgeStipVertexArray@UCWaterVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z` |
| 0x00BFC140 | `?Resize@EdgeArray_CWaterFanBaseVertex@@QAE_NHPAVCMovableResource@@@Z` | `?Resize@?$CEdgeStipVertexArray@UCWaterFanBaseVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z` |
| 0x00C04F90 | `@set_data_type@4` | `_set_data_type` |
| 0x00C09830 | `?ScalarDeletingDestructor_00c09830@T@@QAEPAXI@Z` | `??_GCAudioParamBlock@@QAEPAXI@Z` |
| 0x00C0A860 | `?CAnimateThing_SetAsFinished@@YIXPAVCAnimateThing@@HPAX@Z` | `?SetLoopCount@CEventPlayOptions@LHA@@QAEXH@Z` |
| 0x00C0A880 | `?CAnimateThing_SetAsFinished@@YIXPAVCAnimateThing@@H_N@Z` | `?SetInterruptable@CEventPlayOptions@LHA@@QAEX_N@Z` |
| 0x00C0B900 | `?OperatorDelete_thunk_00c0b900@@YIXPAX@Z` | `?FreeData@CString@@SIXPAUCStringData@@@Z` |
| 0x00C1AFB0 | `?GetIntMember_00c1afb0@T@@QAEHXZ` | `?GetCount@?$PKCStaticQueue@USFileRequest@@@@UAEKXZ` |
| 0x00C1AFC0 | `?CompareMembersGreaterEqual_00c1afc0@T@@QAEHXZ` | `?IsFull@?$PKCStaticQueue@USFileRequest@@@@UAEJXZ` |
| 0x00C36C70 | the same | `?Lookup@CAmbientScene@@QAEPAUCSequenceItem@@K@Z` |
| 0x00C3A7D0 | `?ApplyGainToFrame@CRampedParam@@QAEXAAVCCodaFrame@@K@Z` | `?ApplyGainToFrame@CInterpolatedFloat@@QAEXAAVCCodaFrame@@K@Z` |
| 0x00C3A9E0 | `?Read@CReaderBase_00c4b300@@QAEJPAXK@Z` | `?Read@CBufferedRangeReader@@QAEJPAXJ@Z` |
| 0x00C4BB20 | `?Put@?$PKCStaticQueue@W4CUnprovenStaticQueueWord_00C4BB20@@@@UAEXABW4CUnprovenStaticQueueWord_00C4BB20@@@Z` | `?Push@?$PKCStaticQueue@K@@UAEJPBK@Z` |
| 0x00C4BC00 | `?GetIntMember_00c4bc00@T@@QAEHXZ` | `?GetCount@?$PKCStaticQueue@K@@UAEKXZ` |
| 0x00C4BC10 | `?CompareMembersGreaterEqual_00c4bc10@T@@QAEHXZ` | `?IsFull@?$PKCStaticQueue@K@@UAEJXZ` |
| 0x00C4BEB0 | `?Take@?$PKCStaticQueue@W4CUnprovenStaticQueueWord_00C4BB20@@@@UAE?AW4CUnprovenStaticQueueWord_00C4BB20@@XZ` | `?Pop@?$PKCStaticQueue@K@@UAEKXZ` |
| 0x00C4BF80 | `?HoverHornetQueen_GetNextCirclePoint_h@@YIJPAUCAIStateGroup_HoverHornetQueen@@H@Z` | `?OldestIndex@?$PKCStaticQueue@K@@QAEHXZ` |
| 0x00C5D1F0 | `?ScaleAccumulate16Ramp@Row00c5d1f0@@YAXPBFKPAJFF@Z` | `?sse2MixFade@SalMixerSSE2@@YAXPBFKPAJFF@Z` |
| 0x00C6AC90 | `?MixBlockRamped@CSoundMixer@@QAEXPBFFF@Z` | `?MixSourceMonoFade@CSalBaseReverb@@QAEXPBFGF@Z` |
| 0x00C8DB60 | the same | `@ilog2@4` |
| 0x00C8DB80 | `__v_writestring` | `@_v_writestring@12` |
| 0x00C8DBB0 | `__v_readstring` | `@_v_readstring@12` |
| 0x00C8E120 | `__vorbis_unpack_info` | `@_vorbis_unpack_info@8` |
| 0x00C8E200 | `__vorbis_unpack_comment@8` | `@_vorbis_unpack_comment@8` |
| 0x00C8E2E0 | `__vorbis_unpack_books@8` | `@_vorbis_unpack_books@8` |
| 0x00C8E6E0 | `__vorbis_pack_info` | `@_vorbis_pack_info@8` |
| 0x00C8E790 | `__vorbis_pack_comment@8` | `@_vorbis_pack_comment@8` |
| 0x00C8EA70 | the same | `@vorbis_commentheader_out@8` |
| 0x00C918C0 | `_min_curve` | `@min_curve@8` |
| 0x00C91980 | `_max_curve` | `@max_curve@8` |
| 0x00C942B0 | `_precomputed_couple_point@20` | `@precomputed_couple_point@20` |
| 0x00C954F0 | `_bitreverse` | `@bitreverse@4` |
| 0x00C9EC20 | `@ilog2@4` | `@ilog@4` |
| 0x00C9EC40 | the same | `@mapping0_pack@12` |
| 0x00C9ED80 | the same | `@mapping0_unpack@8` |
| 0x00CA1E00 | `_render_point@20` | `@render_point@20` |
| 0x00CA1E50 | `_vorbis_dBquant` | `@vorbis_dBquant@4` |
| 0x00CA2010 | `_render_line0@20` | `@render_line0@20` |
| 0x00CA20A0 | `_accumulate_fit@28` | `@accumulate_fit@28` |
| 0x00CA2280 | `_fit_line@16` | `@fit_line@16` |
| 0x00CA2480 | `_inspect_error@28` | `@inspect_error@28` |
| 0x00CA26A0 | `_post_Y` | `@post_Y@12` |
| 0x00CA26C0 | the same | `@floor1_fit@16` |
| 0x00CA39C0 | the same | `@floor0_inverse2@16` |
| 0x00CA3A40 | `_cheby` | `@cheby@8` |
| 0x00CA4160 | the same | `@vorbis_lpc_to_lsp@12` |
| 0x00CB2710 | `?CancelCompString@@YGXPAUHWND__@@_NH@Z` | `?CancelCompString@@YIXPAUHWND__@@_NH@Z` |
| 0x00CB27F0 | `?InitCompStringData@@YAXXZ` | `?InitCompStringData@@YIXXZ` |
| 0x00CB2820 | `?DrawCaret@@YAXKKK@Z` | `?DrawCaret@@YIXKKK@Z` |
| 0x00CB2D90 | `?SetSupportLevel@@YAXK@Z` | `?SetSupportLevel@@YIXK@Z` |
| 0x01224830 | the same | `_$E1` |
| 0x00C8E580 | the same | `@vorbis_synthesis_headerin@12` |
| 0x00C94AE0 | the same | `@_vp_couple@40` |
| 0x00C9FE70 | the same | `@ilog@4` |
| 0x00C9FEA0 | the same | `@res0_pack@8` |
| 0x00CA00E0 | the same | `@res0_look@8` |
| 0x00CA1790 | the same | `@ilog@4` |
| 0x01224600 | the same | `_$E1` |
| 0x012248B0 | the same | `_$E1` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x013CAA28 | `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A` | `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A` | 0x009A60D0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0072AB40 | CPersistContext CTCSpecialAbilities | none |
| 0x00773B20 | CGameEvent CMainGameComponent CMemoryBuffer CPlayer CPlayerManager CTCBase CTCInventoryBase CTCShop CThing CThingPlayerCreature | none |
| 0x009A60D0 | CCountedPointer CDeviceResetCallback CDisplayManager CInitBaseClass CMeshBankManager CSystemManager SCountBlock _RTL_CRITICAL_SECTION | CScratchBuffer SRegisteredEntry |
| 0x009A64B0 | CSystemManager CWideString | WNDCLASSEXW |
| 0x009A6B90 | CClass_009a6b90 | none |
| 0x009A6EE0 | CCountedPointer_009a6b90 SCountBlock | none |
| 0x009B7870 | CCharString CDefClassInfo PairULongDefClassInfo random_access_iterator_tag | none |
| 0x009BE800 | CDisplayManager | none |
| 0x009F1730 | S | none |
| 0x00A37BE0 | CCharString CClassTypeInfo CList | none |
| 0x00A4B200 | CASuspendableProcessVTable | none |
| 0x00A54130 | list_T_00a54130 | none |
| 0x00A544C0 | list_T_00a544c0 | none |
| 0x00A55670 | C3DAnimationSequenceData C3DVectorWord __false_type random_access_iterator_tag vector | none |
| 0x00A5C300 | C4DVector | none |
| 0x00A5C510 | C4DVector | none |
| 0x00A6CA20 | C3DMeshVolume CCharString CKeyPairCompareLess CPhysicsMesh CVectorMap pair | none |
| 0x00A6CA80 | C3DMeshVolume CCharString CKeyPairCompareLess CPhysicsMesh CVectorMap pair | none |
| 0x00A6CBC0 | C3DMeshVolume CBasicString CCharString CKeyPairCompareLess CPhysicsMesh CVectorMap pair | none |
| 0x00A6FC40 | C3DMeshVolume CBasicString CCharString CKeyPairCompareLess CVectorMap pair | none |
| 0x00A6FCB0 | C3DMeshVolume CBasicString CCharString CKeyPairCompareLess CVectorMap pair | none |
| 0x00A73CE0 | C_00a73ce0 | none |
| 0x00A76240 | CNavBlockedQuadTreeNode_Retail | none |
| 0x00A98620 | Pair | none |
| 0x00AAB850 | CActiveSound CBaseClassNonCopyable CCharString CSoundEmitterLH | none |
| 0x00AB6B10 | CInputManagerDX DIPROPDWORD DIPROPHEADER IDirectInput8W | DIDEVICEINSTANCEW DIPROPRANGE |
| 0x00AB6DE0 | CInputManagerDX IDirectInput8W | none |
| 0x00AB78D0 | CJoystickDX | none |
| 0x00AD5B50 | SKeyPair8 | none |
| 0x00AD8770 | COptimisedPrimitive | none |
| 0x00AE8B50 | CKeyPairCompareLess CParticleEmitterDatabase CSymbolMap CVectorMap _STLP_alloc_proxy __false_type pair random_access_iterator_tag vector | none |
| 0x00AE9F40 | CKeyPairCompareLess pair | none |
| 0x00AF22C0 | CCharString CKeyPairCompareLess CMatrix3x4 CParticleSystem CParticleUpdateCCompareParamDesc CParticleUpdateCCompareVector CParticleUpdateParameters CVectorMap | none |
| 0x00AF3D90 | C00af3d90 | none |
| 0x00AF3DA0 | C00af3da0 | none |
| 0x00AF5870 | CParticleSystem | none |
| 0x00AF5890 | S | none |
| 0x00B05B10 | CCharString CKeyPairCompareLess CMatrix3x4 CParticleSystem CParticleUpdateCCompareParamDesc CParticleUpdateCCompareVector CParticleUpdateParameters CVectorMap | none |
| 0x00B161A0 | C3DVector COrbitSettings COrbitState | none |
| 0x00B16D50 | CMatrix3x4 COrbitSettings COrbitState CPSCBase CPSCOrbit | none |
| 0x00B201D0 | CMatrix3x4 CParticleSystem | none |
| 0x00B2FAC0 | OF | none |
| 0x00B6C0D0 | CSubPatchSorterEntry | none |
| 0x00B6CC90 | CSubPatchSorterEntry _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00B81450 | CArray CEngineClothSimulationMeshBase CParticleSimulation CParticleSimulationRenderData vector | none |
| 0x00BED690 | CCompositeSurfaceInfo pair | none |
| 0x00BEDBB0 | CCompositeSurfaceInfo | none |
| 0x00BEDFE0 | CCompositeSurfaceInfo CKeyPairCompareLess __false_type __true_type pair random_access_iterator_tag | none |
| 0x00BF38F0 | CCountedResourcePointer CEngineLandscapeMemoryManager CEngineLandscapePatch COwnedResource | CLandscapeLayerMesh |
| 0x00BF9290 | CBankFile CCharString CDataInputStream CEngineTexturePalette CGraphicDataBank CPaletteEntry CRetailVector | none |
| 0x00BF97A0 | CCharString CEngineTexturePalette CPaletteEntry vector | none |
| 0x00BFBE40 | CVertex EdgeArray_CVertex | none |
| 0x00BFBF40 | CFanBaseVertex EdgeArray_CFanBaseVertex | none |
| 0x00BFC040 | CWaterVertex EdgeArray_CWaterVertex | none |
| 0x00BFC140 | CEngineLandscapeMemoryManager CWaterFanBaseVertex EdgeArray_CWaterFanBaseVertex | none |
| 0x00C04F90 | z_stream_s | ct_data_s internal_state tree_desc_s |
| 0x00C09830 | T | none |
| 0x00C0A860 | CAnimateThing | none |
| 0x00C0A880 | CAnimateThing | none |
| 0x00C1AFB0 | T | none |
| 0x00C1AFC0 | T | none |
| 0x00C27AF0 | CCodaPlayback | none |
| 0x00C36C70 | CAmbientScene CSequenceList | none |
| 0x00C3A9E0 | CReaderBase_00c4b300 | none |
| 0x00C4BB20 | CDebugBreak CString CUnprovenStaticQueueInterface PKCStaticQueue | none |
| 0x00C4BC00 | T | none |
| 0x00C4BC10 | T | none |
| 0x00C4BEB0 | CDebugBreak CString CUnprovenStaticQueueInterface PKCStaticQueue | none |
| 0x00C4BF80 | CAIStateGroup_HoverHornetQueen | none |
| 0x00C6AC90 | CSoundMixer | none |
| 0x00C8DB80 | OggVorbis_File PKCBufferedReader alloc_chain codec_setup_info drft_lookup ogg_packet ogg_page ogg_stream_state ogg_sync_state oggpack_buffer private_state vorbis_block vorbis_comment vorbis_dsp_state vorbis_info vorbis_info_mode | none |
| 0x00C8DBB0 | OggVorbis_File PKCBufferedReader alloc_chain codec_setup_info drft_lookup ogg_packet ogg_page ogg_stream_state ogg_sync_state oggpack_buffer private_state vorbis_block vorbis_comment vorbis_dsp_state vorbis_info vorbis_info_mode | none |
| 0x00C8E120 | OggVorbis_File PKCBufferedReader alloc_chain drft_lookup ogg_packet ogg_page ogg_stream_state ogg_sync_state oggpack_buffer private_state vorbis_block vorbis_comment vorbis_dsp_state vorbis_info vorbis_info_mode | codec_setup_info |
| 0x00C8E200 | OggVorbis_File PKCBufferedReader alloc_chain codec_setup_info drft_lookup ogg_packet ogg_page ogg_stream_state ogg_sync_state oggpack_buffer private_state vorbis_block vorbis_comment vorbis_dsp_state vorbis_info vorbis_info_mode | none |
| 0x00C8E2E0 | codec_setup_info vorbis_comment vorbis_info | none |
| 0x00C8E580 | vorbis_comment vorbis_info | codec_setup_info |
| 0x00C8E6E0 | vorbis_info | codec_setup_info |
| 0x00C8E790 | OggVorbis_File PKCBufferedReader alloc_chain codec_setup_info drft_lookup ogg_page ogg_stream_state ogg_sync_state oggpack_buffer private_state vorbis_block vorbis_comment vorbis_dsp_state vorbis_info vorbis_info_mode | ogg_packet |
| 0x00C9EC40 | vorbis_info | vorbis_info_mapping0 |
| 0x00C9ED80 | bitrate_manager_state codebook private_state static_codebook vorbis_block vorbis_block_internal vorbis_dsp_state vorbis_info | bitrate_manager_info codec_setup_info highlevel_byblocktype highlevel_encode_setup vorbis_info_mapping0 vorbis_info_psy_global |
| 0x00CA00E0 | bitrate_manager_state codebook private_state static_codebook vorbis_block vorbis_block_internal vorbis_dsp_state vorbis_info | bitrate_manager_info codec_setup_info highlevel_byblocktype highlevel_encode_setup vorbis_info_psy_global vorbis_info_residue0 |
| 0x00CA36E0 | vorbis_block vorbis_dsp_state vorbis_info | codec_setup_info |
| 0x00CB2820 | CompStringAttribute IMEUI_APPEARANCE tagRECT | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CDefinitionManager.h | FABLE_RETAIL_CDEFINITIONMANAGER_CDEFCLASSINFO_NAMED | makes the record CDefClassInfo public, so that 0x009B7870 can name it | 0x009B7870 |
| engine/CDisplayManager.h | FABLE_RETAIL_CDISPLAYMANAGER_COMPRESSEDTEXTURES | declares IsSupportingCompressedTextures() | 0x009BE800 |
| engine/CDisplayManager.h | FABLE_RETAIL_CDISPLAYMANAGER_REMOVEDEVICERESETCALLBACK | declares RemoveDeviceResetCallback | 0x009A60D0 |
| engine/CEdgeStipVertexArray.h | FABLE_RETAIL_CEDGESTIPVERTEXARRAY_RESIZE | Resize(long, CMovableResource*), with its body | 0x00BFBE40 0x00BFBF40 0x00BFC040 0x00BFC140 |
| engine/CEnginePrimitiveOcclusionInfo.h | FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_MANAGER_FRIEND | lets CEnginePrimitiveOcclusionManager read InvisibleFrames; how the source gave it access is not known | 0x00B2FAC0 |
| engine/CEnginePrimitiveOcclusionManager.h | FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SELFROWS_GETOCCLUDEDFRAMES | declares GetOccludedFrames without the other members of the bigger switch | 0x00B2FAC0 |
| engine/CPSCBase.h | FABLE_RETAIL_CPSCBASE_GETCURRENTPOSITIONLOCAL | declares GetCurrentPositionLocal and gives SetUpdateStarted its body | 0x00B16D50 |
| engine/CParticleEmitterDatabase.h | FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DELETEEMITTERTEMPLATE | declares DeleteEmitterTemplate(long) | 0x00AE8B50 |
| engine/CParticleSystem.h | FABLE_RETAIL_CPARTICLESYSTEM_CLEAR | declares Clear() | 0x00AF5890 |
| engine/CParticleSystem.h | FABLE_RETAIL_CPARTICLESYSTEM_KILL | declares Kill() | 0x00AF5870 |
| engine/CParticleSystem.h | FABLE_RETAIL_CPARTICLESYSTEM_PEEKEMITTERTRANSFORM_SIBLINGS | declares PeekEmitterEndTransform() and PeekEmitterInverseTransform(), private as in the PDBs | 0x00AF22C0 0x00AF3D90 0x00AF3DA0 0x00B05B10 0x00B201D0 |
| engine/CPhysicsMesh.h | FABLE_RETAIL_CPHYSICSMESH_HASCONTAINMENTVOLUME | declares HasContainmentVolume | 0x00A6CBC0 |
| engine/CPhysicsMesh.h | FABLE_RETAIL_CPHYSICSMESH_HASNAVIGATIONLINELISTINFO | declares HasNavigationLineListInfo() | 0x00A73CE0 |
| engine/CSoundEmitterLH.h | FABLE_RETAIL_CSOUNDEMITTERLH_ACTIVESOUND_BANK_CTOR | declares the constructor of CActiveSound for a sample of a bank; descriptive parameters | 0x00AAB850 |
| engine/CString.h | FABLE_RETAIL_CSTRING_FREEDATA | declares the static FreeData(CStringData*) | 0x00C0B900 |
| engine/CSystemManager.h | FABLE_RETAIL_CSYSTEMMANAGER_INITWINDOW | declares InitWindow(long, long), private as in the PDBs | 0x009A64B0 |
| engine/CSystemManager.h | FABLE_RETAIL_CSYSTEMMANAGER_UNINITIALISE | declares Uninitialise() | 0x009A60D0 |
| engine/CTCShop.h | FABLE_RETAIL_CTCSHOP_OPENSHOPPINGINTERFACE | declares OpenShoppingInterface() | 0x00773B20 |
| engine/CTCSpecialAbilities.h | FABLE_RETAIL_CTCSPECIALABILITIES_ONSERIALISE | declares the virtual OnSerialise(CPersistContext&, bool), slot 1 of the table 0x0126683C | 0x0072AB40 |
| engine/CTCSummonSpell.h | FABLE_RETAIL_CTCSUMMONSPELL_CURRENTCREATURE | declares the private static CurrentCreatureGlobalDefNum and makes CTCSpecialAbilities a friend | 0x0072AB40 |
| engine/CVectorMap.h | FABLE_RETAIL_CVECTORMAP_CONST_UPPERBOUND_COUNT_FIRST | UpperBound const in the wording that reads the count first, as the switch for LowerBound does | 0x00A6FCB0 |
| engine/DirectInputDevice8.h | FABLE_RETAIL_DIRECTINPUT8_ENUMDEVICES | gives EnumDevices of IDirectInput8W its parameters | 0x00AB6DE0 |
| engine/DirectInputDevice8.h | FABLE_RETAIL_DIRECTINPUTDEVICE8_WITHOUT_DEVICE | leaves the device interface out of the header, for a row that needs IDirectInput8W only | 0x00AB6B10 0x00AB6DE0 |
| libpk/PKCBufferedReader.h | FABLE_RETAIL_PKCBUFFEREDREADER_READBLOCK | declares ReadBlock, the landed row 0x00C4B890; descriptive name | 0x00C3A9E0 |
| libpk/PKCStaticQueue.h | FABLE_RETAIL_PKCSTATICQUEUE_BODIES | the bodies of GetCount, IsFull and OldestIndex | 0x00C1AFB0 0x00C1AFC0 0x00C4BC00 0x00C4BC10 0x00C4BF80 |
| libpk/PKCStaticQueue.h | FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP | the bodies of Push and Pop; reads engine/CString.h | 0x00C4BB20 0x00C4BEB0 |

**Tests.** The tests that link their row were run again with one error at a time in the row or in the shared header it uses. All 333 errors in 105 rows were caught. 29 tests that held a copy of the function or of an old class are new and link the row: 0x00773B20 0x00AB78D0 0x00A55670 0x00BF9290 0x00BF97A0 0x00C9FE70 0x00C9FEA0 0x00CA00E0 0x00CA1790 0x009BE800 0x009F1730 0x00A73CE0 0x00A76240 0x00AF3D90 0x00AF3DA0 0x00AF5890 0x00C0A860 0x00C0A880 0x00C0B900 0x00C36C70 0x00A6CBC0 0x00A6FC40 0x00A6FCB0 0x00AB6B10 0x00AB6DE0 0x00B16D50 0x00BF38F0 0x01224600 0x012248B0. The tests of MODEL_TESTS.tsv hold a copy of the function; some of them are respelled. Against Fable.exe itself, bytes and call targets of every row: `EXE C_NTEXT_10 rows 120 equal to Fable.exe 120 other bytes 0 other target 0`; second comparison, with tables, strings and exception data: `RETAIL rows 120 {EQUAL: 120}`.

**Comments.** Head comments that named a helper, a local class or a propagated label name the function now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 19, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00BEDBB0, 0x00C27AF0.
- Slot names against the homes: all 27 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- 0x01224600 and 0x012248B0 compute the same constant as 0x01224830 (CLOUD_MAX_XY_DIAMETER) into two floats that nothing else in Fable.exe names, 0x01436E04 and 0x014378B4. The two files are written as 0x01224830 now, so the constants 0x012A1138 and 0x012A1140 have only the names that the compiler gives them. The floats keep their descriptive names: which file of the original they belong to is not known.
- A C++ header for the rest of libvorbis (codec_setup_info, ogg_packet, the mode, mapping, residue and psy records, lsfit_acc). Rows that write them for themselves: 0x00C8E120 0x00C8E580 0x00C8E6E0 0x00C8E790 0x00C94AE0 0x00C9EC40 0x00C9ED80 0x00C9FEA0 0x00CA00E0 0x00CA20A0 0x00CA2280 0x00CA26C0 0x00CA36E0.
- The rows of `PKCStaticQueue<CCodaFrame*>` outside the kit (0x00C49B10 0x00C49B20 0x00C49E30 0x00C49F10 0x00C49FE0) still write these bodies out.
- Three data names of FableWin.pdb that 0x009A60D0 does not use yet: 0x0138E074 `?g_PendingLoadedGlyphsHead@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A` (now g_RegisteredEntries), 0x0129AB30 `?g_MaxPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KB` (now g_RegisteredEntryCount), 0x013CA608 `?NoInstances@CSystemManager@@0EA` (now g_SystemInitialiseCount, also in 0x009A6610). The entries are the struct of engine/PendingLoadedGlyph.h (now SRegisteredEntry). They need a kit of their own: lines in reloc_bindings.tsv, data_vas.tsv and descriptive_names.tsv, the row 0x009A6610, and in the header a maximum that is read from memory.
- 15 tests hold a copy of the function (MODEL_TESTS.tsv).
- 0x00C4BB00, 0x00C4BE80, 0x00C4B270, 0x00C4B300 and the table 0x012B8364 need the name `PKCStaticQueue<unsigned long>` together.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 120.
- Behaviour tests (`logs/kit_tests.log`): 120 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 120 rows pass, 0 stop.
- Call targets (step 4c): C_NTEXT_10: 588 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 5 funclet rows left out
- Row data (step 4d): C_NTEXT_10: 120 rows read, 124 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 120 row objects, 0 clashes; 104 new self names, 28 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 1; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NTEXT_10 renamed homes 104 call sites 174 groups to look at 11
- Local classes (`local_models.py`): 119 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 561 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 18 homes, 0x009A6B90, 0x009A6EE0, 0x009B7870, 0x00A54130, 0x00A544C0, 0x00A98620, 0x00AD5B50, 0x00AD8770, 0x00BFBE40, 0x00BFBF40, 0x00BFC040, 0x00BFC140, 0x00C09830, 0x00C1AFB0, 0x00C1AFC0, 0x00C4BC00, 0x00C4BC10, 0x00C4BF80, go from strong to pick-any: 2 deleting destructors, 16 template functions and members of class templates (0x009A6B90, 0x009A6EE0, 0x009B7870, 0x00A54130, 0x00A544C0, 0x00A98620, 0x00AD5B50, 0x00BFBE40, 0x00BFBF40, 0x00BFC040, 0x00BFC140, 0x00C1AFB0, 0x00C1AFC0, 0x00C4BC00, 0x00C4BC10, 0x00C4BF80).
- Full gate, all steps, on this stage: GATES_PASS on a7fd3c414d (`logs/land_check.log`).

## Landing

- Queue subject: land: 120 rows stand on the names of the PDBs, of libvorbis and of the shared headers: 30 rows of libvorbis and ImeUi.cpp compile with /Gr, helper names and copies of STLport functions are gone (120 rows)
- Body: Work of the combined order (names and wrong copies). The libvorbis files and ImeUi.cpp are compiled with /Gr, so their functions carry the names @name@N and YI.. without a written calling convention. Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now. CJoystickDX and CSystemManager call IsApplicationInputFocus, the name of all three PDBs. No function changes its bytes.
