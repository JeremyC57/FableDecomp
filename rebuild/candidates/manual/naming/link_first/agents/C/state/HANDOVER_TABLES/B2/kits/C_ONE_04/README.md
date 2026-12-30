# C_ONE_04: 172 addresses get one name each

Account C kit. 173 rows (and two thin rows whose text does not change: 0x00BED440 includes 0x00BECBA0, 0x00C6BE60 includes 0x00C6BDC0), 7 respelled tests, 12 shared headers with new text behind 12 switches that are off by default, 2 new headers. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 0e2f320750, gated at 06a2017d4c. Built with VC7.1 RTM (cl 13.10.3077) at 0e2f320750, gated at 06a2017d4c.

**On top: open work and what needs reading**

- **Two tests that include their row's source take the new names:** 0x007B7A70 (`VALUE_DISPLAY_DURATION`) and 0x00C44AB0 (`CAudioParamBlock::GetGain`; it now also checks the gain that comes back).
- **OPEN WORK, 73 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's object is still to be written. 0x006BB1E0 0x006BB790 0x009D52D0 0x00AA0FA0 0x00AA2110 0x00AF4E10 0x00BECBA0 0x00BEDB60 0x00BEE990 0x00BF67F0 0x00C13840 0x00C19610 0x00C1EFC0 0x00C30840 0x00C38550 0x00C3A970 0x00C3E890 0x00C40F50 0x00C56EC0 0x00C5DD70 0x00C62320 0x00C6BDC0 0x00CB6B00 0x00CB6EA0 0x00CB6F10 0x00CB72A0 0x00CB7D60 0x00CBA1F0 0x00CBBE50 0x00CBC2B0 0x00CD283C 0x00CD2C3A 0x00CD2D28 0x00CD2D37 0x00CD3604 0x00CD3640 0x00CDB790 0x00CDB7C0 0x00CDB7F0 0x00CFF9A0 0x00D34E80 0x00D6B240 0x00D701C0 0x00D7F880 0x00DA0E40 0x00E54C10 0x00E7FB80 0x00ED43D0 0x00F25980 0x00F25F90 0x00F26920 0x00F26C30 0x00F27D10 0x00F2D1C0 0x0121AC30 0x0121AC70 0x0121ACA0 0x0121ACD0 0x0121AD20 0x0121AD50 0x0121AD80 0x0121ADC0 0x0121ADF0 0x0121E3D0 0x0121ED60 0x0121F220 0x0121F630 0x01221BF0 0x01221C00 0x01221C10 0x01221CC0 0x01221CF0 0x01223C80
- **93 rows change in names only** and keep the old test too (reason "names only"). 5 rows have a test that links their object, respelled with the names: 0x0066FAB0 0x00C0B180 0x00D87CB0 0x00E32FE0 0x00E75BA0.
- **Two homes go from strong to pick-any and need account A's list** (HOME_CHANGE.tsv), each inline by a source: 0x00D701C0 `CHTG_FreedomFighter::Main` (FableWin.pdb: q_hangingtreegood.hpp 1348-1370) and 0x00ED43D0 `CV_StatueMasterScript::GetAngleBasedOnTimeOfDay` (v_statuemaster.hpp 47-58). A helper in an unnamed namespace uses each, so that the compiler writes the body; it is scaffolding, not retail.
- **0x00C40F50 `sal_gainToLevel` is the static function of engine/SalMath.h now**, as in the SDK's CODAApi.lib (storage class static in three objects); the row holds no body of its own, a helper takes the address. The object's symbol is static, so home_change.py reports no change and the strong-definition check finds no outer copy to compare. Fable.exe holds two more copies, 0x00C42D00 and 0x00C88010: no second name and no wrong copy, each file has its own. 0x00C42F50, which writes out the body, comes later (LATER_ROWS.tsv).
- **0x00D701C0 has one more helper, `UseScriptedThingHandle`.** Measured without it: the compiler expands the destructor of the script handle in Main (it calls `~CCountedPointer` and `~CBaseObject`), Fable.exe calls the destructor 0x007E74D0, so the own function is not equal.
- **0x00C3D090 keeps its own name and its strong kind as at HEAD**; only the global in it gets its one name `CODA_Error` (0x0143BB48). It is an ordinary function that Fable.exe expands behind its definition in its own .cpp; its rename waits for the rows of that file (LATER_ROWS.tsv).
- **0x00CD3604 `_Rb_tree::_M_create_node` stands as an explicit specialisation in the row** (malloc and placement new, as HEAD's text): with STLport's body the object gets an unused copy of `allocator<_Rb_tree_node<..>>::allocate` (28 bytes) that differs from its home 0x00E9A270. This text has no such copy and no local class.
- **19 rows go from strong to pick-any by their kind (template instances, implicit members)** and need no line: 0x00BEDB60 0x00BEE990 0x00CB62F0 0x00CB6B00 0x00CB6EA0 0x00CB6F10 0x00CD283C 0x00CD2C3A 0x00CD2D28 0x00CD2D37 0x00CD3604 0x00CD3640 0x00CDB790 0x00CDB7C0 0x00CDB7F0 0x00D34E80 0x00E54C10 0x00F27D10 0x00F2D1C0.
- **Two new headers**, because one class stood in three rows each and no header had it: engine/CWaterSeaGenerator.h (0x00B6D420 0x00BE9140 0x00BE9150; class and LoadSea from Ego_r.pdb and FableWin.pdb, its one member is descriptive) and libpk/CRACBuffer.h (0x00C4BFA0 0x00C4BFC0 0x00C4C030; descriptive, libpk has no PDB; layout of the landed 0x00C4C080 and 0x00C3BF30).
- **One tracker move ends in a stand-in state, by the tracker's pattern:** 0x012B8DC0 has the compiler's own name `__GUID_00000001_0000_0010_8000_00aa00389b71` alone now (0x00C56EC0 named it `KSDATAFORMAT_SUBTYPE_PCM`). It is what `__uuidof` makes; six such names stand at HEAD in the same state.
- **0x00C19610 `PKCTRAllocator::FreeAndClear` becomes a thin row** of 0x00C19340's file, which defines this function strong (its caller keeps a local in a register only with the body in sight). Its flags follow that file: `/EHsc` comes to the catalog line (CATALOG_EDITS.tsv). 0x00C19340 itself does not change.
- **Two rows respell nothing** and are on the builder's `--model` list (model.tsv): 0x00BECBA0 (a switch goes out, so that it no longer writes a copy under a name that changes) and 0x00ED4420 (it expands the function of 0x00ED43D0 as an inline member, which takes the new name). leafeq.py proves their own functions unchanged.
- **Inline control, 0x00CFF9A0:** one new forceinline, `clear()` of the map class that the row defines itself: Fable.exe calls `_Rb_tree::clear` 0x00CD3699 directly there. No new pragma in any row; 0x00CD3604 keeps HEAD's size mode for the whole file.
- **Copies without a home: 164 in 36 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 75 (no proof of the name); not found: 43; too short to search: 46.
- **Two copies have other bytes than a copy of the same name in another landed object:** `~CCompositeSurfaceInfo` in 0x00BEDB60 and 0x00BEE990; the 60 bytes stand in Fable.exe at 0x00AF6570 and 0x00BA7F40.
- **103 names of DESCRIPTIVE.tsv.** 10 are whole symbols of the GameCODA SDK's CODAApi.lib, 16 rest on the binding of one landed caller (0x00C0B180 0x00C16670 0x00C16680 0x00C19610 0x00C4BFA0 0x00C4BFC0 0x00C4C030 0x00CAA3C0 0x00CBA1F0 0x00CD237A 0x00CD283C 0x00CD2C3A 0x00CD2D37 0x00CDB7F0 0x00F37D30 0x0143BB44), 77 are best evidence (libpk and the statics of unnamed namespaces have no PDB name; template instances follow from their users). None stands in one of the three PDBs (raw search).
- **Section alignment:** as in Fable.exe for all rows but 0x00CD2D28, which is aligned to 16 at HEAD too while its address is not a multiple of 16.
- **Class tables:** 17 of 19 objects with a class table are GATE2 OK; 0x00CFF9A0 and 0x00E7F7F0 keep HEAD's verdict, line for line. Six get better: 0x00AF4E10 0x00BEDB60 0x00BEE990 0x00D6B240 0x00D701C0 0x00D7F880.
- **Classes and casts:** 67 rows still define classes of their own that a shared header has too and that stood there at HEAD under the same name (LOCAL_KEPT.tsv). Three rows get a cast: 0x00C2A340 (the key index of the map system holds CResourceWorld, the landed caller 0x00C36EA0 calls the item CSequenceTrack), 0x00CB72A0 (its own symbol keeps HEAD's name SKeyedRecordValue for the CScriptInfo of the pair), 0x00C62150; 0x00C3E890, 0x00CA8090 and 0x00E02E50 one or two C casts.
- **New local classes (kit/local_models.py): no STOP, 2 REVIEW lines, no header has them:** `CClock` (0x00C2D0F0, one member) and `CRegistryKey` (0x00C73820, two members). Fourteen texts were written for it on the shared headers: 0x01224C30 0x00B6D420 0x00BE9140 0x00BE9150 0x00C2A340 0x00C4BFA0 0x00C4BFC0 0x00C4C030 0x00CB72A0 0x00CDB530 0x00CDB730 0x00D87CB0 0x00DA0E40 0x00E7FB80.
- **Gate steps 7c and 7d, run dry on the trial objects** (logs/eqdry.txt): 93 rows with an unchanged test equal HEAD's whole object under a map of names (RENAME.tsv); the own function of all 173 passes leafeq.py. 7 rows change names only in the code but gain a linker directive, `__fltused` or change order of two names, so they must not stand in RENAME.tsv: 0x00C62320 0x00CB6B00 0x00CBC2B0 0x00F25980 0x00F25F90 0x00F26920 0x00F26C30.
- **For a later kit:** 0x00CB72A0 keeps HEAD's own name `CStringKeyedRecordMap00cb72a0::Add`; it is the Add or Insert of `CVectorMap<CCharString, CScriptInfo>`. `CGridCursorWorld` (0x00C2A340, 0x00C2A390) and `CResourceRegistry` are one object under two names.
- **C_NSOUND_3, C_NHARD_4, C_ONE_01, C_ONE_03 and C_ONE_07 have landed, C_ONE_02 is on its way.** No common row, no common header and no renamed callee. The second name of 0x00C2A150 went with C_NSOUND_3; the kit gives its one name a descriptive line. 0x00C26280 takes the switch `FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS` that C_NSOUND_3 brought; no header is common with these four kits or with C_ONE_05.

## 1. What changes

86 functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00BDCBB0 | `void CEngineLandscapeMap::InvalidateEdge(long, long, long, long)` | `void CEngineLandscapeMap::InvalidateEdge(long, long, long, LANDSCAPE_EDGE_STRIP_SIDE)` | PDB |
| 0x00BE9140 | `C00be9140 * C00be9140::M(void)` | `CWaterSeaGenerator::CWaterSeaGenerator(void)` | PDB |
| 0x00BE9150 | `void C00be9150::M(void)` | `CWaterSeaGenerator::~CWaterSeaGenerator(void)` | PDB |
| 0x00BEDB60 | `std::pair<long, CCompositeSurfaceInfo> * UninitCopy_PairLongCompositeSurfaceInfo_00bedb60(std::pair<long, CCompositeSurfaceInfo> const *, std::pair<lo...` | `std::pair<long, CCompositeSurfaceInfo> * std::__uninitialized_copy<std::pair<long, CCompositeSurfaceInfo> *, std::pair<long, CCompositeSurfaceInfo> *>...` | descriptive: best-evidence:header-template-instance |
| 0x00BEE990 | `void sort_heap(CSurfacePair *, CSurfacePair *, CKeyPairCompareLess)` | `void std::sort_heap<std::pair<long, CCompositeSurfaceInfo> *, CKeyPairCompareLess<long, CCompositeSurfaceInfo>>(std::pair<long, CCompositeSurfaceInfo>...` | PDB |
| 0x00BF67F0 | `void Native::Tree::InvalidateEdge(long, long, long, Native::LANDSCAPE_EDGE_STRIP_SIDE)` | `void CLandscapeBackgroundTreeNode::InvalidateEdge(long, long, long, LANDSCAPE_EDGE_STRIP_SIDE)` | PDB |
| 0x00C0B180 | `float MultiplyMaskedParams(CRampedParam const *, unsigned long, float, unsigned long)` | `float MultiplyMaskedParams(float, CRampedParam const *, unsigned long, unsigned long)` | descriptive: one-source:caller-binding |
| 0x00C0DDB0 | `void CString::AppendSigned_00C0DDB0(int)` | `void CString::Append(long)` | descriptive: best-evidence |
| 0x00C0DE00 | `void CString::AppendSigned_00C0DE00(int)` | `void CString::Append(unsigned long)` | descriptive: best-evidence |
| 0x00C13840 | `void std::vector<PKCRequest_00c14560 *>::_Xlen(void) const` | `void std::vector<PKCStreamRequest *>::_Xlen(void) const` | descriptive: best-evidence:header-template-instance |
| 0x00C16670 | `void ForwardToGlobalVirtual_00c16670(T *)` | `void * PoolAlloc(unsigned long)` | descriptive: one-source:caller-binding |
| 0x00C16680 | `void ForwardToGlobalVirtual_00c16680(T *)` | `void PoolFree(void *)` | descriptive: one-source:caller-binding |
| 0x00C19610 | `long GetNoLevels(CTexture *, int, void *)` | `void PKCTRAllocator::FreeAndClear(PKCTRRedblackNode **)` | descriptive: one-source:caller-binding |
| 0x00C1E640 | `void CUnprovenPointerArray<CUnprovenPointerElement_00C1E640>::Expand(unsigned long)` | `void CPtrArray<CBlendEntry *>::Grow(unsigned long)` | descriptive: best-evidence:header-template-instance |
| 0x00C1EFC0 | `CFactoryProduct * CFactory::Create(unsigned long, CFactorySource *)` | `CItem * CFactory::Create(unsigned long, CItem *)` | descriptive: best-evidence |
| 0x00C26280 | `int CWorld::DrawGetEnvironment(unsigned int)` | `bool CStreamBuffer::Covers(long)` | descriptive: best-evidence |
| 0x00C2A340 | `long CMappedValueOwner_00c2a340::LookupMappedValue(SKeyPair const &)` | `CSequenceTrack * CGridCursorWorld::FindTrack(CGridCellKey const &)` | descriptive: best-evidence |
| 0x00C2D0F0 | `int T::GetIntMember_00c2d0f0(void)` | `unsigned long CClock::GetTime(void) const` | descriptive: best-evidence |
| 0x00C30840 | `SInstanceEntry * CInstanceOwner_00c30840::CreateNewInstance(void)` | `CString & CLoadLog::AddError(void)` | descriptive: best-evidence |
| 0x00C31970 | `CUnprovenRecord_00c31970::CUnprovenRecord_00c31970(void *)` | `PKSerialiseCParser::PKSerialiseCParser(IDataStream *)` | descriptive: best-evidence |
| 0x00C334F0 | `bool T::Check(Thing *)` | `_CODA_Release@4` | descriptive: one-source:gamecoda-sdk |
| 0x00C38550 | `CThingSearchTools * CAIStateGroupBase_PeekThingSearchTools(CAIStateGroupBase *)` | `void CSoundAtmosChannel::Update(void)` | descriptive: best-evidence |
| 0x00C3E760 | `bool CAudioDevice_00c3e760::BeginFrame(void)` | `bool CSalPlatform::ReadyToProcess(void)` | descriptive: one-source:gamecoda-sdk |
| 0x00C3E890 | `long CAudioDevice_00c3e760::RenderFrame(void)` | `int CSalPlatform::ProcessOutput(void)` | descriptive: one-source:gamecoda-sdk |
| 0x00C40E20 | `void CAudioOwner7C_Retail::func_00c40e20(void)` | `void CCodaEnvironment::Process(void)` | descriptive: one-source:gamecoda-sdk |
| 0x00C40F50 | `long AmplitudeToMillibels(float)` | `int sal_gainToLevel(float)` | descriptive: one-source:gamecoda-sdk |
| 0x00C438F0 | `void CBankFile::SetBankUpdateStatus(CCharString *)` | `void CCodaSource::SetPlayCursor(unsigned int)` | descriptive: one-source:gamecoda-sdk |
| 0x00C44AB0 | `void CAmbientEmitter::Initialize(void)` | `float CAmbientEmitter::GetAdjustedVolume(void)` | descriptive: best-evidence |
| 0x00C4BFA0 | `bool CBankFile::IsAligned(unsigned int)` | `bool CRACBuffer::IsAligned(unsigned long)` | descriptive: one-source:caller-binding |
| 0x00C4BFC0 | `unsigned long C_00c4bfc0::M(void)` | `unsigned long CRACBuffer::GetAlignment(void)` | descriptive: one-source:caller-binding |
| 0x00C4C030 | `bool CAlignedRange_00c4c030::IsAligned(void) const` | `bool CRACBuffer::IsAligned(void) const` | descriptive: one-source:caller-binding |
| 0x00C59890 | `void CCodaVoice::UpdateVibrato(SVibratoParams const *)` | `void CSalBaseVoice::CalcPitchLFO(_CPITCHLFO const *)` | descriptive: one-source:gamecoda-sdk |
| 0x00C5AB50 | `void CCodaVoice::UpdateModulation(SModulationParams const *)` | `void CSalSwBaseVoice::CalcMultiFuncLFO(_CMULTIFUNCLFO const *)` | descriptive: one-source:gamecoda-sdk |
| 0x00C5DB30 | `C00c5db30 * C00c5db30::M(void)` | `CDSoundAccelerationQuery::CDSoundAccelerationQuery(void)` | descriptive: best-evidence |
| 0x00C61BE0 | `void CFixedArray::Add(long)` | `void CPKArray::Add(unsigned long)` | descriptive: best-evidence |
| 0x00C62150 | `CWorld * CTools::GetWorld(CWorldOwnerRef const &)` | `CHandleTable * CAmbientChannel::GetHandleTable(CAmbientSource *)` | descriptive: best-evidence |
| 0x00C62320 | `CStreamCursor_00c62320::CStreamCursor_00c62320(void *)` | `CAmbientTrigger::CAmbientTrigger(unsigned long)` | descriptive: best-evidence |
| 0x00C73820 | `void C00c73820::M(unsigned long)` | `void CRegistryKey::Attach(HKEY__*)` | descriptive: best-evidence |
| 0x00C77780 | `void C_00c77780::M(unsigned long)` | `void CFloatReverbParameterTranslator::Create(CFloatReverbConstants *)` | descriptive: one-source:gamecoda-sdk |
| 0x00C9CB60 | `int Math_ComputeByteChunkCount(int)` | `@LACING_ADJUST@4` | PDB |
| 0x00CA8090 | `int C_00b38810::M(int)` | `long CBasePin::CompleteConnect(IPin *)` | descriptive: best-evidence |
| 0x00CA9B70 | `long CDynamicOutputPin::ChangeMediaTypeHelper(CMediaType const *)` | `long CDynamicOutputPin::ChangeMediaTypeHelper(CMediaType const *)` | descriptive: best-evidence |
| 0x00CAA3C0 | `void CMemAllocator::ReallyFree(void)` | `void CMemAllocator::ReallyFree(void)` | descriptive: one-source:caller-binding |
| 0x00CB62F0 | `PairCharStringScriptInfo * CopyBackward_PairCharStringScriptInfo_00cb62f0(PairCharStringScriptInfo *, PairCharStringScriptInfo *, PairCharStringScript...` | `std::pair<CCharString, CScriptInfo> * std::__copy_backward<std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo> *, int>(std::pai...` | descriptive: best-evidence:header-template-instance |
| 0x00CB6B00 | `void __pop_heap(PairCharStringScriptInfo *, PairCharStringScriptInfo *, PairCharStringScriptInfo *, PairCharStringScriptInfo, CKeyPairCompareLess, lon...` | `void std::__pop_heap<std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo>, CKeyPairCompareLess<CCharString, CScriptInfo>, int>(s...` | descriptive: best-evidence:header-template-instance |
| 0x00CB6EA0 | `void __insertion_sort(PairCharStringScriptInfo *, PairCharStringScriptInfo *, CCompareScriptName)` | `void std::__insertion_sort<std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo>>(std::pair<CCharString, CScriptInfo> *...` | descriptive: best-evidence:header-template-instance |
| 0x00CB6F10 | `void sort_heap(SScriptInfoPair *, SScriptInfoPair *, CKeyPairCompareLess)` | `void std::sort_heap<std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo>>(std::pair<CCharString, CScriptInfo> *, std::...` | PDB |
| 0x00CB7D60 | `long CScriptManager::FindScriptBinding(CCharString const &) const` | `bool CScriptBase::IsEntityScriptBound(CCharString const &) const` | PDB |
| 0x00CBA1F0 | `std::pair<CCharString, CScriptBindingPtr> * CVectorMap<CCharString, CScriptBindingPtr, CCompareString<CScriptBindingPtr>>::LowerBound(CCharString cons...` | `std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> const * CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareS...` | descriptive: one-source:caller-binding |
| 0x00CBBE50 | `void __insertion_sort(SKeyedNameRecord *, SKeyedNameRecord *, CKeyPairCompareLess)` | `void std::__insertion_sort<std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, CKeyPairCompareLess<unsigned __int64, ...` | descriptive: best-evidence:header-template-instance |
| 0x00CBC2B0 | `void FinalInsertionSort_SElement24_00cbc2b0(SElement24 *, SElement24 *, SCompare)` | `void std::__final_insertion_sort<std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, CKeyPairCompareLess<unsigned __i...` | descriptive: best-evidence:header-template-instance |
| 0x00CD237A | `std::pair<CCharString const, CUnprovenValue4_00cd237a>::pair<CCharString const, CUnprovenValue4_00cd237a>(std::pair<CCharString const, CUnprovenValue4...` | `std::pair<CCharString const, EScriptActiveStatus>::pair<CCharString const, EScriptActiveStatus>(std::pair<CCharString const, EScriptActiveStatus> cons...` | descriptive: one-source:caller-binding |
| 0x00CD283C | `void ** Construct_00cd283c(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<CCharString const, EScriptActiveStatus>>::_Rb_tree_base<std::pair<CCharString const, EScriptActiveStatus>>(std::allocator...` | descriptive: one-source:caller-binding |
| 0x00CD2C3A | `CRetailList_node0x18::node * CRetailList_node0x18::Buynode(CRetailList_node0x18::value_type_00cd237a const &)` | `std::_Rb_tree_node<std::pair<CCharString const, EScriptActiveStatus>> * std::_Rb_tree<CCharString, std::pair<CCharString const, EScriptActiveStatus>, ...` | descriptive: one-source:caller-binding |
| 0x00CD2D28 | `T * T::Init(int)` | `std::vector<CScreenFilterSThingByPass>::vector<CScreenFilterSThingByPass>(std::allocator<CScreenFilterSThingByPass> const &)` | descriptive: best-evidence:header-template-instance |
| 0x00CD2D37 | `ListNodeOwner_00cd2d37 * ListNodeOwner_00cd2d37::CList_InitSentinelNode(unsigned long, unsigned long)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, EScriptActiveStatus>, std::_Select1st<std::pair<CCharString const, EScriptActiveStatus>>, std:...` | descriptive: one-source:caller-binding |
| 0x00CD3604 | `CRetailList_node0x24::node * CRetailList_node0x24::Buynode(CRetailList_node0x24::value_type const &)` | `std::_Rb_tree_node<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>> * std::_Rb_tree<CCharString, std::pair<CCharString const,...` | descriptive: best-evidence:header-template-instance |
| 0x00CD3640 | `std::map_T_00cd3640 * std::map_T_00cd3640::map(void)` | `std::map<CCharString, EScriptActiveStatus, std::less<CCharString>>::map<CCharString, EScriptActiveStatus, std::less<CCharString>>(void)` | PDB |
| 0x00CDB790 | `void Destroy_00cdb790(CElement *, CElement *)` | `void std::_Destroy<CConversation *>(CConversation *, CConversation *)` | descriptive: best-evidence:header-template-instance |
| 0x00CDB7C0 | `void Destroy_00cdb7c0(CElement *, CElement *)` | `void std::_Destroy<CFireHeartPatternDef *>(CFireHeartPatternDef *, CFireHeartPatternDef *)` | descriptive: best-evidence:header-template-instance |
| 0x00CDB7F0 | `void Destroy_00cdb7f0(CElement *, CElement *)` | `void std::_Destroy<CArenaRoundDef *>(CArenaRoundDef *, CArenaRoundDef *)` | descriptive: one-source:caller-binding |
| 0x00D15170 | `TeleportData & TeleportData::operator=(TeleportData const &)` | `NScript::CQ_BountyHuntScript::TeleportData & NScript::CQ_BountyHuntScript::TeleportData::operator=(NScript::CQ_BountyHuntScript::TeleportData const &)` | PDB |
| 0x00D18C50 | `TeleportData::TeleportData(TeleportData const &)` | `NScript::CQ_BountyHuntScript::TeleportData::TeleportData(NScript::CQ_BountyHuntScript::TeleportData const &)` | PDB |
| 0x00D34E80 | `CRetailVector_poly0x34::~CRetailVector_poly0x34(void)` | `void std::vector<CFireHeartPatternDef>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00D9ECF0 | `void CMC_MinionGuard::SetTarget(CScriptThing const &)` | `void NScript::CQ_MinionCampScript::CMC_MinionGuard::SetTarget(CScriptThing const &)` | PDB |
| 0x00DA0D90 | `bool NScript::CQ_MinionCampScript::FindFurthestSpawnPoint(std::list<CScriptThing> const &, CScriptThing const *&, float &)` | `bool NScript::CQ_MinionCampScript::FindFurthestSpawnPoint(std::list<CScriptThing> const &, CScriptThing const *&, float &)` | PDB |
| 0x00DA0E40 | `void NScript::CQ_MinionCampScript::GetRandomSpawnPoint(CRetailList_CScriptThing &, CScriptThing &)` | `void NScript::CQ_MinionCampScript::GetRandomSpawnPoint(std::list<CScriptThing> const &, CScriptThing &)` | PDB |
| 0x00DF2090 | `void CScript_00df2090::Init(bool)` | `void NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::FollowHero(bool)` | PDB |
| 0x00E1E040 | `void TransferBinaryIn_00e1e040(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CQR_EscortTraderScript::EscortTraderQuestStage>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CQR_EscortTraderScri...` | PDB |
| 0x00E32FE0 | `void CChunkCollectionIndicator::OnPredicateFail(void)` | `void NScript::CV_ArcheryCompetitionScript::UpdateGameScore(void)` | PDB |
| 0x00E38EB0 | `void TransferBinaryIn_00e38eb0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CV_AssassinAttacksScript::AA_LocationIdentifier>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CV_AssassinAttacksS...` | PDB |
| 0x00E54C10 | `CRetailVector_poly0x5c::~CRetailVector_poly0x5c(void)` | `void std::vector<CConversation>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00E57530 | `void CBS_Teacher::LookForBook(void)` | `void NScript::CV_BookCollectingScript::CBS_Teacher::LookForBook(void)` | PDB |
| 0x00E6AF20 | `void CV_ChapelOfEvilScript::WatchForAcolyteHit(CScriptThing)` | `void NScript::CV_ChapelOfEvilScript::WatchForAcolyteHit(CScriptThing)` | PDB |
| 0x00E76040 | `void CGameflowScript::DeclareGossipCategories(void)` | `void NScript::CV_ExposeMayorScript::GossipSetup(void)` | PDB |
| 0x00E7F7F0 | `void CBountyHuntActivationChecker::RespawnFishermen(void)` | `void NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker::RespawnFishermen(void)` | PDB |
| 0x00E7FB80 | `void CBountyHuntActivationChecker::RemoveFishermen(void)` | `void NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker::RemoveFishermen(void)` | PDB |
| 0x00E9A270 | `void CV_HeroDuelScript::WatchForHeroEnteringCave(void)` | `void NScript::CV_HeroDuelScript::WatchForHeroEnteringCave(void)` | PDB |
| 0x00ED43D0 | `float NScript::CV_StatueMasterScript::GetTimeOfDayFraction(void)` | `float NScript::CV_StatueMasterScript::GetAngleBasedOnTimeOfDay(void)` | PDB |
| 0x00ED99D0 | `CCharString CTB_Bard::GetRandomSpeech(void)` | `CCharString NScript::CV_TalentlessBardScript::CTB_Bard::GetRandomSpeech(void)` | PDB |
| 0x00EFE9F0 | `void CBenTestScriptsScript::FadeEntityOut(CScriptThing const *, bool)` | `void NScript::CBenTestScriptsScript::FadeEntityOut(CScriptThing const &, bool)` | PDB |
| 0x00F079D0 | `void CAT_BanditAlly::SwitchBanditAllegience(void)` | `void NScript::CQ_AmbushTradersScript::CAT_BanditAlly::SwitchBanditAllegience(void)` | PDB |
| 0x00F27D10 | `CRetailVector_poly0x38::~CRetailVector_poly0x38(void)` | `void std::vector<CHeroSoulsWaveDef>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00F2D1C0 | `CRetailVector_poly0x64::~CRetailVector_poly0x64(void)` | `void std::vector<CFeatDef>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x00F35A00 | `bool CSpawnedFuncBase_TestPredicate(CSpawnedFuncBase *)` | `bool CSpawnedFuncBase::TestPredicate(void) const` | PDB |
| 0x00F37D30 | `CGPUScratchBufferTextureManager::CResourceEntry * std::__copy_backward_ptrs<CGPUScratchBufferTextureManager::CResourceEntry>(CGPUScratchBufferTextureM...` | `CGPUScratchBufferTextureManager::CResourceEntry * std::__copy_backward_ptrs<CGPUScratchBufferTextureManager::CResourceEntry *, CGPUScratchBufferTextur...` | descriptive: one-source:caller-binding |

- Catalog names: 63 modules or names and one line of flags, and 70 names of the oracle table are respelt with their homes; 69 manifest lines, 87 labels.
- **TABLE_ADD.tsv deletes two lines of HEAD's reloc_bindings.tsv, each a second name of its address that no landed object binds after the kit:** the class table name of `CParticleUpdateParameters` without its template arguments for 0x0125FFDC, and `map<..>::clear` for 0x00CD3699 (home `_Rb_tree<..>::clear`). The deleted name goes on in unused copies (0x00CBFB7D, 0x00CFF9A0): 5 bytes, a jump to 0x00CD3699. The same function stands in Fable.exe at 0x00CD3A11, so NOHOME_BOOK.tsv books the name there.

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
| engine/CBankFileAsync.h | 1,422 |
| libpk/CLoadMessageList.h | 1,392 |
| libpk/CGridCursor.h | 327 |
| libpk/CAmbientTrigger.h | 260 |
| engine/CCodaSource.h | 228 |
| libpk/CAmbientSource.h | 224 |
| engine/CLandscapeBackgroundPatch.h | 217 |
| engine/CSalOpenALReverb.h | 53 |
| engine/CLandscapeBackgroundTreeNode.h | 28 |
| engine/NScript_CV_FishingCompetitionScript.h | 16 |
| engine/CQ_HeroSoulsNostroScript.h | 5 |
| stlport/fable_list_base_decl.h | 4 |

| Switch | Header | Stands in |
|---|---|---|
| `FABLE_RETAIL_CBANKFILEASYNC_POOLALLOCFLAGS_ONE` | CBankFileAsync.h | CBankFileAsync |
| `FABLE_RETAIL_CCODASOURCE_SETPLAYCURSOR_ONE` | CCodaSource.h | CCodaSource |
| `FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE` | CLandscapeBackgroundPatch.h | file scope |
| `FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE` | CLandscapeBackgroundPatch.h | file scope |
| `FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_INVALIDATEEDGE_ONE` | CLandscapeBackgroundTreeNode.h | CLandscapeBackgroundTreeNode |
| `FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_ENTITIES_ONE` | CQ_HeroSoulsNostroScript.h | NScript > CQ_HeroSoulsNostroScript |
| `FABLE_RETAIL_CSALBASEREVERB_CLEAR_ONE` | CSalOpenALReverb.h | CSalBaseReverb |
| `FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CBOUNTYHUNTACTIVATIONCHECKER_ONE` | NScript_CV_FishingCompetitionScript.h | NScript > CV_FishingCompetitionScript |
| `FABLE_RETAIL_CAMBIENTSOURCE_UPDATE_ONE` | CAmbientSource.h | CAmbientSource |
| `FABLE_RETAIL_CAMBIENTTRIGGER_CTOR_ONE` | CAmbientTrigger.h | CAmbientTrigger |
| `FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE` | CGridCursor.h | file scope |
| `FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE` | CGridCursor.h | CGridCursorWorld |
| `FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE` | CGridCursor.h | CGridCursorWorld |
| `FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE` | CLoadMessageList.h | file scope |
| `FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE` | CLoadMessageList.h | CLoadMessage |
| `FABLE_RETAIL_STLP_LIST_BASE_DECL_CLEAR_ONE` | fable_list_base_decl.h | std > _List_base |

## 3. Evidence

On the built objects (stage of this kit, the objects of the LAND_BUILDER run):

- Against Fable.exe alone (exekit.sh, rc 0): 175 of 175 objects EQUAL, all bytes and every relocation's target, by both readers. logs/names_here.tsv holds the names whose `?A0x` number follows the compile path and the two C names of libogg.
- Pre-check PASS, LAND_BUILDER PASS (logs/precheck.log, logs/land_check.log); kit tests 175 of 175 PASS (logs/kit_tests.log).
- Steps 7c and 7d on the objects of HEAD and of the build: 175 pass, 0 stop. home_change.py --report: 175 measured, 21 changed (the 19 instances and the 2 stated homes above), 154 unchanged.
- Step 6b: 0 clashes, 0 outside copies. Step 3d: 0 orphans. Call targets: 1,444 references, 0 BAD, 0 second names.

On the trial objects, before the build:

- Against Fable.exe alone: 173 of 173 rows EQUAL (`retail.sh`); `exe.py` 173 equal, 0 other bytes, 0 other targets.
- Tests: 173 pass, 168 of them alone and 5 with the row's object.
- leafeq.py: 173 of 173 own functions unchanged under the kit's names.
- Pre-check (land_check.sh with LAND_PRE=1): PASS. 206 tracker moves: 126 to agree_descriptive, 43 to agree_pdb, 36 to agree_std, 1 to standin; 0 addresses gain a name outside the list.
- Gate step 6b: 175 rows, 0 clashes, 15 landed objects hold a copy of a new own name, all pick-any and identical (tree of real files at 0e2f320750); 0x00C40F50 is static and has no outer copy to compare; 17 old debts of HEAD stay
- Gate step 5 (pk_all): C_ONE_04 175 rows, 0 findings, 0 with a slot-0 home.
- Header proof (equiv_check.py): the 3,343 rows that read one of the changed headers, source and test: 0 preprocessed texts differ.

## Not checked

- The links with all landed objects and the full gate (account A, at the landing), and errors put into the objects.

## Landing

- Queue subject: `land: 172 addresses with several names or a stand-in name have one name each now (C_ONE_04)`
- No used copy differs from its home (no USED_OK.txt), no unwind row without its `Unwind@` mark (17 run along).
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
