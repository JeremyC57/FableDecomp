# C_RES_2: thirteen resource and landscape functions take their PDB signatures

Account C kit (builder CB2), 13 rows, 3 shared headers. Follow-up of C_RES_1 (landed 2b3d6ffd69), whose rows call these functions. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH.

## 1. What changes, and why

**Problem.** Nine landed functions had a signature that both PDBs contradict: a pointer for a reference, a missing const, a missing owner parameter or a private member as public. Their landed callers used still other spellings, so callers and homes did not meet.

**Cure.** Each function takes the spelling that Ego_r.pdb and FableWin.pdb have, and its landed callers follow in the same kit.

| Row | Function now | What was wrong |
|---|---|---|
| 0x009C8250 | `CTextEntry(CCountedPointer<CBankFileAsyncData>&, const CDataBankTextEntry*)` | const on the reference, none on the owner; the owner's class stood outside NGameText |
| 0x009CCDF0 | `CBankFile::FindIndexByFilename(const CCharString&, long) const` | not const |
| 0x00A24430 | `C3DMeshLODInfo(const C3DMeshInfo*, unsigned long)`, private | public, pointer to non-const, `unsigned char` |
| 0x00ABF100 | `C3DMeshMaterial::LoadBinary(CMemoryDataInputStream&, const CGraphicDataBank*)` | two pointers, the second to CBankFile |
| 0x00ABF840 | `C3DMeshMaterial::InitialiseFromFileData(const C3DMeshFileEngineMaterialChunk&, const CGraphicDataBank*)` | second parameter CBankFile* |
| 0x00BD9AF0 | `CEngineLandscapeMemoryManager::AllocVirtual(long, CMovableResource*)` | second parameter `long unused` |
| 0x00BDD2F0 | `CEngineLandscapeMap(const CEngineMap*, long)` | pointer to non-const |
| 0x00BF90A0 | `CEngineTexturePalette(const CGraphicDataBank*, bool, unsigned long)` | pointer to non-const |
| 0x00BFBC80 | `CEngineLandscapeMemoryManager::AllocArrayOfObjects<CLocalDetailPrimitiveMeshZSpriteBatch::CObject>(long, CMovableResource*)` | second parameter `void*`, local classes |

The other four rows only call them: 0x009C8340 `CDataBankTextEntry::BeginLoading`, 0x00B67140 `CEngineLandscapeRenderer::CreateMap`, 0x00BF8030 `CLandscapeBackgroundTreeNode::ProcessBackgroundLoading` and 0x00BFB210 `CLocalDetailPrimitiveMeshZSpriteBatch::Load`. They keep their names.

**Three rows are written again on the shared headers.** 0x009C8340 used two old copies of the game text classes and renamed classes with `#define`; it has the form of its landed twin 0x009C80F0 now. 0x00BFB210 and 0x00BFBC80 described ten classes of their own; those are gone.

**The global at 0x01436EA8.** Two rows called it `g_pEngine` and `g_pEngineLandscape`. It is `NEngineInternal::GPLandscapeRenderer`, as in the landed header.

**Headers.** Add-only, off by default, no layout change:

| Header | Opt-in | What |
|---|---|---|
| engine/CBankFile.h | FABLE_RETAIL_CBANKFILE_FINDINDEXBYFILENAME | one declaration |
| engine/CEngineLandscapeMemoryManager.h | FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_ALLOCARRAYOFOBJECTS | the member template and its body, which stood in 0x00BFBC80 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_LOAD | the override of slot 8 and the 16-byte record CObjectEntry |

Two asserts of the third header are pinned to their line numbers (`FABLE_STATIC_ASSERT_AT`), so no object of another row changes.

**Casts and keywords.** No new FORCEINLINE, noinline, pragma, volatile or reinterpret_cast; the FORCEINLINE helpers of 0x00BFB210 and 0x00BFBC80 are gone. Two const_casts are new: 0x00A24430 stores the pointer in `MeshInfo` and 0x00BDD2F0 in `Map`; both PDBs have the parameter as pointer to const and the member as pointer to non-const.

**Changed comments.** The `// Leaf:` lines of the nine functions, and the first lines that name their parameters. 0x009C8340 names its callees. 0x00ABF840 calls the byte at +0x8c RetailMode, its PDB name. 0x00BF8030 says whose allocator it calls.

**Rows (13).** 0x009C8250 0x009C8340 0x009CCDF0 0x00A24430 0x00ABF100 0x00ABF840 0x00B67140 0x00BD9AF0 0x00BDD2F0 0x00BF8030 0x00BF90A0 0x00BFB210 0x00BFBC80

**Homes that turn pick-any.** SELECTION

## 2. Copies, tests, checks

**Copies that differ from retail.** NOWNEQ At HEAD: HEADNEQ.

**Outside copies.** OUTSIDE

**Class tables.** VTAB

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all three, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py`): all 13 agree.
- Rows that include the three headers: all 1,304 landed rows (sources and tests) that reach one of them read the same preprocessed text with the headers of HEAD and with those of the kit, 0 differing lines.
- Local classes (`local_models.py`): LOCAL
- Build: BUILT. Behaviour tests: TESTS
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

**Not in the kit.**

- 0x00A8C158, a caller of LoadBinary, lies in the function 0x00A8BFF0 (2,571 bytes), which has no landed row. That call is open.
- EXTRAOPEN

## Landing

- Queue subject: land: thirteen resource and landscape functions take their PDB signatures
- Body: nine functions had a wrong signature (pointer for reference, missing const, missing owner, public for private); they and their landed callers use the spelling of both PDBs. 0x009C8340, 0x00BFB210 and 0x00BFBC80 stand on the shared headers. Three add-only header opt-ins.
