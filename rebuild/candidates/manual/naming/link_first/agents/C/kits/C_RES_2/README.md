# C_RES_2: nine resource and landscape functions take their PDB signatures

Account C kit (builder CB2), 19 rows, 3 shared headers. Follow-up of C_RES_1 (landed 2b3d6ffd69), whose rows call these functions. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at fd1acdffc5; the pre-check ran at 8ed20201b0, and none of the kit's files had changed in between.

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

**Thin row 0x00A2B690** (`??_GC3DMeshLODInfo@@UAEPAXI@Z`, landed with C_RES_1). Its text had a constructor of its own with the true name and an empty body, only to make the compiler write the class table. With 0x00A24430 under its true name that would be a second strong body, so the row now includes the file of 0x00A24430, whose constructor writes the table and the deleting destructor. The bytes and the name of 0x00A2B690 do not change; its test checks the same as before.

**0x00A24A80 (C3DMeshInfo::BeginLoadingStats)** expands the constructor of 0x00A24430 from a local class, and that local constructor had exactly the old name of 0x00A24430. It takes the parameter types of its sister 0x00A256F0 (BeginLoading) now, `(const C3DMeshInfo*, unsigned char)`. The function's own name and bytes do not change. This parameter type is ours: both PDBs have `(const C3DMeshInfo*, unsigned long)`. The compiler keeps a copy of the expanded constructor and nothing calls it. Its code is the code of the home (51 bytes; the 64 of the home are its length with padding), only its name differs: under the PDB's name it would stand beside the strong home. Open work, next kit C_LODINFO_1: both rows with the shared engine/C3DMeshLODInfo.h, so that the copy has the home's name.

**Casts and keywords.** No new FORCEINLINE, noinline, pragma, volatile or reinterpret_cast; the FORCEINLINE helpers of 0x00BFB210 and 0x00BFBC80 are gone. Three const_casts are new: 0x00A24430 and 0x00A24A80 store the pointer in `MeshInfo` and 0x00BDD2F0 in `Map`; both PDBs have the parameter as pointer to const and the member as pointer to non-const.

**Changed comments.** The `// Leaf:` lines of the nine functions, and the first lines that name their parameters. 0x009C8340 names its callees. 0x00ABF840 calls the byte at +0x8c RetailMode, its PDB name. 0x00BF8030 says whose allocator it calls.

**Four more rows whose text does not change.** 0x00ABEF60 (constructor of C3DMeshMaterial::CFilenames) and 0x00ABF0C0 (its deleting destructor) include the file of 0x00ABF100, 0x009CB330 (deleting destructor of NGameText::CTextEntry) that of 0x009C8250, and 0x00BDD640 (deleting destructor of CEngineLandscapeMap) that of 0x00BDD2F0. They are thin rows without code of their own, so their objects are built from the new text and they stand in the kit to be checked with it. Their names and flags stay.

**Rows (19).** 0x009C8250 0x009C8340 0x009CB330 0x009CCDF0 0x00A24430 0x00A24A80 0x00A2B690 0x00ABEF60 0x00ABF0C0 0x00ABF100 0x00ABF840 0x00B67140 0x00BD9AF0 0x00BDD2F0 0x00BDD640 0x00BF8030 0x00BF90A0 0x00BFB210 0x00BFBC80

**Homes that turn pick-any.** None. The own functions keep the COMDAT selection they had at HEAD.

## 2. Copies, tests, checks

**Copies that differ from retail.** Three, all in 0x00A24A80: the destructors of CCountedPointer<C3DMesh2>, <CBankFileAsyncData> and <CBankFileAsyncEntry>, 40 bytes against the 53 of their homes 0x00A29980, 0x009A4400 and 0x009C9FC0. They are pick-any and nothing in the object uses them. No used copy differs from its home (`usedcopies.py`). At HEAD: the same three.

**Outside copies.** No landed object outside the kit defines one of the new names (step 6b: 181 candidate objects read).

**Class tables.** Nine objects write class tables, eight of them right. 0x00A24A80 has four wrong slots, as at HEAD: its local classes C3DMeshLODInfo and CMeshData name their two functions themselves. The kit C_LODINFO_1, built on this one, puts the row on the shared headers and ends that.

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all three, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py`): one name differs, `C3DMeshInfo::BeginLoadingStats` (0x00A24A80): both PDBs have it const. The name is that of HEAD; C_LODINFO_1 makes it const.
- Rows that include the three headers: all 1,304 landed rows (sources and tests) that reach one of them read the same preprocessed text with the headers of HEAD and with those of the kit, 0 differing lines.
- Local classes (`local_models.py`): 15 row sources, 0 new models.
- Build: 19 rows proven, 23 table lines, 10 rows move to a PDB name. Behaviour tests: 19 PASS
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: passed at e9689f33d5 (`logs/land_check.log`), stage sha c3ba6215ce.

**Not in the kit.**

- 0x00A8C158, a caller of LoadBinary, lies in the function 0x00A8BFF0 (2,571 bytes), which has no landed row. That call is open.
- A comment of the thin row 0x00BDD640 still spells the constructor 0x00BDD2F0 with its old parameter (`PAVCEngineMap`). No code and no table line; the next kit that edits the file corrects it.
- Six functions are still called by a stand-in name, as at HEAD: 0x009C7D90 (Sizeof, not virtual, from 0x009C8250), 0x009FC380 (AddResource, from 0x009C8340), 0x0099ED10 (GetAsLowerCase, from 0x009CCDF0), 0x009D58D0 (GetAsyncEntry, from 0x00A24A80), 0x00BF8C10 (the deleting destructor of CLandscapeBackgroundLoadTask, from 0x00BF8030) and 0x00BF94D0 (_M_insert_overflow, from 0x00BF90A0). Each has its line in the binding table.
- `gDataBankReadPriority` (0x01396314) keeps its descriptive name. 0x009C8340 declared it `long`; it has the type EThreadedFilePriority now, like the landed rows. The tool that predicts the moves does not look at data, so the move of this address was added to EXPECTED_MOVES.tsv by hand.

## Landing

- Queue subject: land: nine resource and landscape functions take their PDB signatures
- Body: nine functions had a wrong signature (pointer for reference, missing const, missing owner, public for private); they and their landed callers use the spelling of both PDBs. 0x009C8340, 0x00BFB210 and 0x00BFBC80 stand on the shared headers. Three add-only header opt-ins.
