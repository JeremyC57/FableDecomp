# C_LOCALBODIES_1: callers no longer hold a body of their own for a function that is landed elsewhere

Account C kit (builder CB2), from plan C6, groups LOCAL_DECL (33 rows) and VERTEXBUFFERBASE_CTOR (2 rows). 35 rows; no shared header, compiler flag or name changes. Built with `respell_batch.py prep / build` (identity lines in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at b274289bcc; the commit of the full gate stands in section 3. It needs no other open kit.

## 1. What changes, and why

**Problem.** Each of these rows carries a body for a function that has a landed row of its own: a stand-in, a shortened version, or the shared header's version with other bytes. The bodies are pick-any (or strong, in 0x00A187C0 0x00ABC080 0x00B05A90 0x00B6FA40 0x00B70230), so a link takes one of two different functions, or stops at the double definition. In several the behaviour is wrong: the destroy loop in 0x00A84940 freed nothing, the CCharString constructor in 0x00B05A90 made no string.

**Edit, in this order of preference.**
- The body goes and the declaration stays, with the landed address beside it (21 rows).
- An existing opt-in of the shared header: 0x009BD910, 0x009C53A0, 0x00B19C60, 0x00B2BD80, 0x00B32F20.
- The class model of the row is replaced by the shared header: engine/C3DMeshVolume.h in 0x00A327E0, 0x00A35360, 0x00A6FF40; engine/C3DMeshFileXAnimatedPrimitiveBlockChunk.h in 0x00AA5C20.
- The row's own model gets retail's body: the CVertexBufferBase constructor (which also clears PVertexBuffer and Stride) in 0x00BB63A0 and 0x00BF3250, __uninitialized_copy in 0x009E76F0 and 0x009E7A50, the empty ~CChunkedFileSaver in 0x00AA7550.

**Four rows of the first build are not in the kit.** The full gate of the 39 row build stopped in step 6b, because another landed row holds the same function too; the kit `C_LOCALBODIES_2` takes them later.

| Row | Why it is out |
|---|---|
| 0x00AC8A60 UpdateCost, 0x00AC96E0 UpdateContractions | UpdateCost is also a strong symbol in 0x00ACD960; the edit made the copy in 0x00AC96E0 pick-any beside two strong ones |
| 0x00BA50A0 SetupStaticBlocks | also a strong symbol in 0x00BA2350, 0x00BA5260 and 0x00BA6240 |
| 0x00A4B020 vector<CLipSyncFrameData>::_M_fill_insert | 0x00A495F0 calls a copy of its own with other bytes |

Comments that described the removed bodies are corrected in the same rows.

**Copies that leave: 31.** The row now only declares the function. The last column gives the differing copies of the function in all landed objects as `name_risk/COPIES.tsv` counts them (made before this kit).

| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |
|---|---|---|---|---|
| 0x00403630 | CCountedPointer<CFileInstaller>::DeleteData | 0x009C53A0 | 11 / 11 | not listed |
| 0x00403D70 | CCountedPointer<CFileInstaller>::ReleaseData | 0x009C53A0 | 53 / 53 | 1; left: 0x00404490 |
| 0x00403DB0 | CCountedPointer<CFileInstaller>::Reset | 0x009C53A0 | 103 / 103 | not listed |
| 0x00404440 | CTBaseSingleton<CFileInstaller>::Get | 0x009C53A0 | 170 / 69 | 0; none left |
| 0x0041BE70 | CEnginePrimitiveHandle::Clear | 0x00B32F20 | 57 / 57 | 9 |
| 0x0041C4A0 | CEnginePrimitiveHandle::~CEnginePrimitiveHandle | 0x00B32F20 | 93 / 93 | not listed |
| 0x0041C500 | CEnginePrimitiveHandle::`scalar deleting dtor' | 0x00B32F20 | 30 / 114 | 22 |
| 0x0099EBF0 | CCharString::CCharString | 0x00B05A90 | 22 / 61 | 6; left: 0x004FE630 0x005ACEDA 0x0099F690 0x0099F9B0 0x00ABEC70 |
| 0x009B3A10 | std::copy<std::pair<unsigned long, unsigned long> const *, std::pair<unsigned long, unsigned long> *> | 0x009B54E0 | 39 / 38 | 1; none left |
| 0x009B4A90 | CArray<unsigned long>::DeallocateMemory | 0x009B6E00 | 39 / 73 | 1; none left |
| 0x009B4AE0 | CArray<unsigned char>::DeallocateMemory | 0x009B5DB0 | 31 / 68 | 1; none left |
| 0x009CA220 | std::uninitialized_fill_n<NGameText::CTextTag *, unsigned int, NGameText::CTextTag> | 0x009CAF60 | 23 / 50 | 0; none left |
| 0x009CABC0 | std::__destroy_aux<NGameText::CDataBankTextEntry *> | 0x009CB4E0 | 35 / 50 | 2; left: 0x009CB1F0 |
| 0x009D2A40 | std::vector<unsigned char>::vector<unsigned char> | 0x00B2BD80 | 101 / 101 | not listed |
| 0x00A18760 | CPhysicsMesh::GetPointIntersectionFromTo | 0x00A187C0 | 95 / 95 | 1; none left |
| 0x00A37BE0 | std::fill<CClassTypeInfo *, CClassTypeInfo> | 0x00A37F40 | 74 / 74 | 1; none left |
| 0x00A3D500 | std::vector<C3DAnimationStateAlpha>::resize | 0x00A3D570 | 117 / 100 | 1; none left |
| 0x00A61270 | std::_Rb_tree<CWideString, std::pair<CWideString const, CChecksumCacheFile::CEntry>, std::_Select1st<std::pair<CWideString const, CChecksumCacheFile::CEntry>>, std::less<CWideString>>::_M_insert | 0x00A61360 | 233 / 233 | 1; none left |
| 0x00A71F40 | CArray<C3DVector>::DeallocateMemory | 0x00A725D0 | 51 / 90 | 1; none left |
| 0x00A7EA30 | std::__copy_ptrs<C2DBoxF const *, C2DBoxF *> | 0x00A81790 | 25 / 57 | 1; none left |
| 0x00A81D90 | std::sort_heap<std::pair<unsigned __int64, bool> *, CKeyPairCompareLess<unsigned __int64, bool>> | 0x00A83AB0 | 137 / 141 | 0; none left |
| 0x00A81E80 | std::sort_heap<std::pair<unsigned __int64, CANavQuadTreeNode *> *, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode *>> | 0x00A83BC0 | 137 / 141 | 0; none left |
| 0x00A82620 | std::fill<std::list<C2DLineF> *, std::list<C2DLineF>> | 0x00A84690 | 31 / 37 | 0; none left |
| 0x00A83420 | std::__destroy_aux<std::pair<unsigned __int64, std::list<C2DLineF>> *> | 0x00A84940 | 19 / 92 | 3; left: 0x00A7A7F0 0x00A852B0 |
| 0x00AA7480 | C3DMeshFileXAnimatedPrimitiveBlockChunk::~C3DMeshFileXAnimatedPrimitiveBlockChunk | 0x00AA5C20 | 43 / 51 | 1; none left |
| 0x00ABAFE0 | C3DMeshFilePrimitiveChunk::PeekVertices | 0x00ABC080 | 102 / 132 | 1; none left |
| 0x00ADBE50 | CVertexGroupBlock::`scalar deleting dtor' | 0x00ADCE60 | 30 / 30 | not listed |
| 0x00ADC190 | std::__destroy_aux<CVertexGroupBlock *> | 0x00ADCE60 | 35 / 141 | 0; none left |
| 0x00AF1D90 | std::__destroy_aux<NParticleEngine::CParticleEmitterInfo *> | 0x00AF1E90 | 35 / 50 | 0; none left |
| 0x00B6E260 | CEngineWaterRenderer::RenderBackgroundList | 0x00B6FA40 0x00B70230 | 379 / 379 | 0; none left |

**Copies that become equal to the landed row: 12** (+ marks a copy that the object did not have before).

| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |
|---|---|---|---|---|
| 0x0041C930 | CSoundInit::CSoundInit | 0x009BD910 | 45 / 45 | 10 |
| 0x0043E470 | CRGBFloatColour::CRGBFloatColour | 0x00B19C60 | 91 / 91 | 10 |
| 0x005136B0 | std::vector<unsigned char>::vector<unsigned char> | 0x00B2BD80+ | - / 77 | 2; left: 0x00998E70 0x00998F60 |
| 0x00514E20 | CArray<unsigned char>::CArray<unsigned char> | 0x00B2BD80 | 38 / 77 | 1; left: 0x00A7AF60 |
| 0x009E27E0 | CVertexBufferBase::CVertexBufferBase | 0x00BB63A0 0x00BF3250 | 55 / 61 | 10 |
| 0x009E5FA0 | std::__uninitialized_copy<CSymbolMap::CSymbolInfo *, CSymbolMap::CSymbolInfo *> | 0x009E76F0 0x009E7A50 | 73 / 64 | 0; none left |
| 0x00A32690 | C3DMeshVolume::~C3DMeshVolume | 0x00A327E0 0x00A35360 0x00A6FF40 | 49 / 60 | 4; left: 0x00A72DD0 |
| 0x00AA8D30 | CChunkedFileSaver::`scalar deleting dtor' | 0x00AA7550 | 30 / 31 | 1; none left |

**Plan entries.** Plan C6 (`agents/C/plans/C6/EDITS.tsv`): 36 entries closed, 2 CVertexBufferBase::CVertexBufferBase, 2 std::__uninitialized_copy, 1 C3DMeshFilePrimitiveChunk::PeekVertices, 3 CArray::DeallocateMemory, 1 CCharString::CCharString, 2 CEngineWaterRenderer::RenderBackgroundList, 1 CPhysicsMesh::GetPointIntersectionFromTo, 1 _Rb_tree::_M_insert, 1 std::__copy_ptrs, 4 std::__destroy_aux, 1 std::copy, 2 std::fill, 2 std::sort_heap, 1 std::uninitialized_fill_n, 1 vector::resize, 1 engine/C3DMeshFileXAnimatedPrimitiveBlockChunk.h, 3 engine/C3DMeshVolume.h, 1 CChunkedFileSaver::`scalar_deleting_dtor', 1 CARRAY, 1 CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY, 1 CRGBFLOATCOLOUR_INITIALISE_CTOR, 1 CSOUNDINIT_INLINE_CTOR_TYPE_LAST, 2 CTBASESINGLETON_GET_DECL. Seven more VERTEXBUFFERBASE_CTOR rows and five LOCAL_DECL rows are edited by plan C5 too (0x00A3EDE0 0x00ABEC70 0x00B52250 0x00B8D780 0x00BABB50 0x00BB6520 0x00BB6E00 0x00BB8690 0x00BBA480 0x00BC1420 0x00BC4CD0 0x00BC4D90) and stay for the table kits.

## 2. Evidence

Every row was compiled at HEAD and with the kit, and the two objects were compared section by section. The function of the row itself is byte-equal in all 35 rows (LEAFEQ.tsv); so is every other function that the tables here do not name.

**Copies that leave (rule R4b).** For 18 of the 31 copies the census of retail calls binds the call of the row itself to the landed row. 5 are called one step further on: the row holds a copy of the caller, that copy is identical to its landed row, and the census of that landed row binds the call. 8 were idle: the compiler emitted them, but nothing that the row's function reaches used them.

| Row | Function that leaves | Caller, landed at | Its census gives |
|---|---|---|---|
| 0x009C53A0 | CCountedPointer<CFileInstaller>::DeleteData | 0x00403DB0 | 0x00403630 |
| 0x009C53A0 | CTBaseSingleton<CFileInstaller>::Get | 0x009C4440 | 0x00404440 |
| 0x00A83AB0 | std::sort_heap<std::pair<unsigned __int64, bool> *, CKeyPairCompareLess<unsigned __int64, bool>> | 0x00A828C0 | 0x00A81D90 |
| 0x00A83BC0 | std::sort_heap<std::pair<unsigned __int64, CANavQuadTreeNode *> *, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode *>> | 0x00A829E0 | 0x00A81E80 |
| 0x00AA5C20 | C3DMeshFileXAnimatedPrimitiveBlockChunk::~C3DMeshFileXAnimatedPrimitiveBlockChunk | 0x00AA7460 | 0x00AA7480 |

Idle copies: std::vector<unsigned char>::vector<unsigned char> in 0x00B2BD80; CEnginePrimitiveHandle::~CEnginePrimitiveHandle in 0x00B32F20; CEnginePrimitiveHandle::`scalar deleting dtor' in 0x00B32F20; CVertexGroupBlock::`scalar deleting dtor' in 0x00ADCE60; CEnginePrimitiveHandle::Clear in 0x00B32F20; CCountedPointer<CFileInstaller>::ReleaseData in 0x009C53A0; CEngineWaterRenderer::RenderBackgroundList in 0x00B70230; CCountedPointer<CFileInstaller>::Reset in 0x009C53A0.

**Helpers that leave with them.** Pick-any inline functions without a landed row, which only the copies above used (nothing in the new objects names them): 0x009C53A0: CCPPointerInfo::CCPPointerInfo, CCountedPointer<CFileInstaller>::IsNull, CCountedPointer<CFileInstaller>::operator*; 0x009CAF60: std::__uninitialized_fill_n<NGameText::CTextTag *, unsigned int, NGameText::CTextTag>; 0x009CB4E0: NGameText::CDataBankTextEntry::`scalar deleting dtor', NGameText::CDataBankTextEntry::~CDataBankTextEntry, std::_Destroy<NGameText::CDataBankTextEntry>; 0x00A81790: std::__copy<C2DBoxF const *, C2DBoxF *, int>, std::random_access_iterator_tag::random_access_iterator_tag; 0x00ABC080: CCountedPointer<C3DMeshFileVerticesChunk const>::CCountedPointer<C3DMeshFileVerticesChunk const><CChunkedFileChunk>; 0x00ADCE60: std::_Destroy<CVertexGroupBlock>; 0x00AF1E90: NParticleEngine::CParticleEmitterInfo::`scalar deleting dtor', NParticleEngine::CParticleEmitterInfo::~CParticleEmitterInfo, std::_Destroy<NParticleEngine::CParticleEmitterInfo>; 0x00B32F20: CIVCountedPointeeBase::GetRefCount, CIVCountedPointeeBase::Release, CIVCountedPointer<CEnginePersistentPrimitiveBase>::GetRefCount, CIVCountedPointer<CEnginePersistentPrimitiveBase>::Release, CIVCountedPointer<CEnginePersistentPrimitiveBase>::Reset, CIVCountedPointer<CEnginePersistentPrimitiveBase>::operator->, CIVCountedPointer<CEnginePersistentPrimitiveBase>::~CIVCountedPointer<CEnginePersistentPrimitiveBase>; 0x00B6FA40: CEngineOcclusionManager::AllocateOccluderHandle, CEngineOcclusionManager::COccluderEntry::COccluderEntry, CEngineOcclusionManager::GetPrevFrameResult, CEngineWaterBackgroundSubPatch::GetOcclusionID, CEngineWaterBackgroundSubPatch::PeekDepth, CEngineWaterBackgroundSubPatch::PeekHeight, CEngineWaterBackgroundSubPatch::PeekWidth, CEngineWaterBackgroundSubPatch::PeekWorldX, CEngineWaterBackgroundSubPatch::PeekWorldY, CEngineWaterBackgroundSubPatch::PeekWorldZ, CEngineWaterBackgroundSubPatch::SetOcclusionID, CMatrix3x4::CMatrix3x4, std::vector<CEngineWaterBackgroundSubPatch *>::begin, std::vector<CEngineWaterBackgroundSubPatch *>::end; 0x00B70230: CEngineOcclusionManager::AllocateOccluderHandle, CEngineOcclusionManager::COccluderEntry::COccluderEntry, CEngineOcclusionManager::GetPrevFrameResult, CEngineWaterBackgroundSubPatch::GetOcclusionID, CEngineWaterBackgroundSubPatch::PeekDepth, CEngineWaterBackgroundSubPatch::PeekHeight, CEngineWaterBackgroundSubPatch::PeekWidth, CEngineWaterBackgroundSubPatch::PeekWorldX, CEngineWaterBackgroundSubPatch::PeekWorldY, CEngineWaterBackgroundSubPatch::PeekWorldZ, CEngineWaterBackgroundSubPatch::SetOcclusionID, CMatrix3x4::CMatrix3x4, std::vector<CEngineWaterBackgroundSubPatch *>::begin, std::vector<CEngineWaterBackgroundSubPatch *>::end.

**Copies that become equal.** Each was compared with the landed row's own object: same bytes, same relocations, same names behind them.

Two rows need a word. 0x00B32F20: the copy of the destructor was reached only from the deleting destructor, which nothing in the object used. 0x00B2BD80: the vector constructor that leaves was called only by its copy of CArray's constructor, which now has retail's body and calls 0x005136B0.

## 3. Checks

- Build: 35 rows proven, 35 unchanged leaves, 0 lines left. Behaviour tests of the rows: 35 PASS (`logs/kit_tests.log`).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed; no residual binder, no move, strict headers and strict leaves refuse no row.
- The kit renames nothing, so it leaves no orphan spelling. Table lines only add the rows' own proven spellings where the table did not have them.
- Full gate: passed at f8d65c4609 (`logs/land_check.log`).

**Not checked.** Account B has a plan for 0x009B54E0 too; it puts its edit on top of this one after the landing. Copies of the same functions in rows outside this kit are not touched (last column of the tables).

**Changed `// Leaf:` comments.** Six rows had only a part of their name in that comment; it now holds the full name that the row's object already had (no name changes): 0x009B54E0, 0x009CB4E0, 0x00ABC080, 0x00ADCE60, 0x00AF1E90 and 0x00BB63A0.

**One new comment line on flags.** 0x009C53A0 gets `// Flags: /O2 /Oy /W3 /d2inlT120`. The catalog compiles the row with `/d2inlT120` already (`CompilerFlags` in `rebuild/build_candidates.ps1`); the row did not say so. No flag changes.

## Landing

- Queue subject: land: 35 rows use the landed function instead of a body of their own
- Body: 35 rows carried a body for a function that has its own landed row: stand-ins, shortened versions or a shared body with other bytes, some of them with wrong behaviour. They now declare the function, take an existing opt-in of the shared header, or have retail's body. No row's own function, no name and no header changes.
