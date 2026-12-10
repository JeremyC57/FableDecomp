# r4_loadtask_respell (agent FIX3)

Coordinator-requested respell run, **based on r1_lbp_loadcomp + r2_tree_staticlod** (land after both, and after r3_tree_loadheader).
It removes the two-names-on-one-address states left by r2 (AAE/QAE StartTree/StartPatchLoadTask) and by the misnamed 0x00BF7B90.

| address | old symbol | new symbol | grade ns / st |
|---|---|---|---|
| 0x00BF6530 | ?StartTreeLoadTask@...@@QAE... | ?StartTreeLoadTask@CLandscapeBackgroundTreeNode@@AAE_NPAVCEngineStaticMapFileBlockManager@@_N@Z | RELOCATION_MATCH / RELOCATION_MATCH (HEAD st HEADER_POLICY) |
| 0x00BF65B0 | ?StartPatchLoadTask@...@@QAE... | ?StartPatchLoadTask@CLandscapeBackgroundTreeNode@@AAE_NJPAVCEngineStaticMapFileBlockManager@@_N@Z | RELOCATION_MATCH / RELOCATION_MATCH (HEAD st HEADER_POLICY) |
| 0x00BF7B90 | ?LoadHeader@CLandscapeBackgroundTreeNodePair_00bf7b90@@QAEXPAVCDataInputStream@@@Z | ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z | RELOCATION_MATCH / RELOCATION_MATCH (HEAD st HEADER_POLICY) |
| 0x00BF8030 | unchanged | unchanged | RELOCATION_MATCH / HEADER_POLICY (as HEAD) |
| 0x00BF84C0 | unchanged | unchanged | RELOCATION_MATCH / HEADER_POLICY (as HEAD) |

## What changed
- `rows/00bf6530.cpp`, `rows/00bf65b0.cpp`: re-authored on the shared `engine/CLandscapeBackgroundTreeNode.h` with r2's STATICLOD opt-in (the
  members private, as both PDBs have them), from the FableWin debug bodies 02de1c00 / 02de1f40. CLandscapeBackgroundLoadTask has no shared
  header; the row-local model now has the Ego_r.pdb member names (LoadingTree, FileBlockManager, FileBlockPos, LOD, IsPatchLoadTask,
  BlockLoading) and FableWin's ctor signature (is_patch, file_block_pos, lod, block_manager). The allocator goes through
  `GPLandscapeRenderer->GetMemoryManager()` as FableWin's operator new does (FABLE_RETAIL_PASS22_WATER_PATCH_LOAD exposes the accessor).
- `rows/00bf7b90.cpp`: renamed and re-authored as `CLandscapeBackgroundSubNodeSplitBranch::Load(CMemoryDataInputStream&)` (Ego_r 00a3f490,
  FableWin 02de6c20): `GetBranch(0).LoadHeader(stream); GetBranch(1).LoadHeader(stream);`. The repo path is unchanged in this run; the catalog
  rename is in relabel.tsv. If the landing renames the source file, update the `#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNodePair00bf7b90_LoadHeader_00bf7b90.cpp"` line in tests/00bf7b90_test.cpp to match.
- `rows/00bf8030.cpp`, `rows/00bf84c0.cpp`: r1's versions plus callee spellings only (split-branch Load takes CMemoryDataInputStream&;
  in 0x00BF8030 the two Start*LoadTask declarations sit under `private:`). No code change.
- `HEADERS/engine/CLandscapeBackgroundSubNodeSplitBranch.h`: add-only opt-in FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_SPLIT_BRANCH_LOAD
  (Load + inline GetBranch from FableWin 02cfddf0). `HEADERS/engine/CLandscapeBackgroundTreeNode.h` is r2's copy, unchanged.
- New tests for 0x00BF6530 / 0x00BF65B0 / 0x00BF7B90 (they include the rows; the old ones were standalone copies of the code).

## Tables
- TABLE_CHANGES.tsv: 4 deletes (QAE StartTree / StartPatch, witness 00bf8030; pointer-spelling LoadHeader -> 00bf7400, witness 00bf7b90;
  ?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCDataInputStream@@@Z, witness 00bf8030) and 1 add (the CMemoryDataInputStream Load,
  witness 00bf8030). Apply after r1's and r2's TABLE_CHANGES.
- relabel.tsv: 00bf7b90 -> CLandscapeBackgroundSubNodeSplitBranch / Load. SELF_SYMBOLS.tsv carries the three new self symbols.
- EXPECTED_MOVES.tsv: 00bf6530 / 00bf65b0 / 00bf7400 split_fixable -> agree_pdb, 00bf7b90 agree_unverified -> agree_pdb.
- No catalog-flag, descriptive-name or T3 change. r2's NAME_FIXES (QAE -> AAE) are done here.

## Debt noticed, not touched (5-row limit)
- 0x00BF8030 / 0x00BF84C0 still bind pre-existing stand-in spellings for other callees: ?Alloc@CMovableResourcePool@@QAEPAXIPAVCMovableResource@@@Z
  -> 0x00BD9AF0 (that is CEngineLandscapeMemoryManager::AllocVirtual), ?g_pEngine@@3PAUCEngineGlobal@@A -> 0x01436EA8 (GPLandscapeRenderer),
  ?ScalarDeletingDestructor@CLandscapeBackgroundLoadTask@@QAEPAXI@Z (nf314's ??_G port), ??1CDataStream@@UAE@XZ. Moving both rows onto the
  shared headers would clear them.
