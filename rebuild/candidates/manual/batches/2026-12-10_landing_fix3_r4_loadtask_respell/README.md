# Landing fix3_r4 (2026-12-10, account A, agent FIX3): the tree-node load-task respells, and 0x00BF7B90 under its PDB name

Built on fix3_r1 + r2 (lands after r1..r3). Clears the two-names-per-address states r2 left and the made-up row at 0x00BF7B90. All five rows
RELOCATION_MATCH non-strict; purity genuine; pk no NEQ. Graded with r1, r2 and r4 table changes applied in order: no RELOC_CONFLICT.
- 0x00BF6530 StartTreeLoadTask and 0x00BF65B0 StartPatchLoadTask: public (QAE) stand-in spellings -> the private (AAE) PDB spellings, re-authored on
  the shared tree-node header (r2's STATICLOD opt-in) from the FableWin bodies; strict RELOCATION_MATCH (HEAD HEADER_POLICY); new tests.
- 0x00BF7B90: the made-up `?LoadHeader@CLandscapeBackgroundTreeNodePair_00bf7b90@@QAEXPAVCDataInputStream@@@Z` is
  `?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCMemoryDataInputStream@@@Z` (Ego_r 00a3f490, FableWin 02de6c20); relabelled
  CLandscapeBackgroundSubNodeSplitBranch::Load (source path unchanged); strict RELOCATION_MATCH (HEAD HEADER_POLICY); new test.
- 0x00BF8030 and 0x00BF84C0: r1's versions with callee spellings only (strict HEADER_POLICY as at HEAD; tests unchanged).
- Header: engine/CLandscapeBackgroundSubNodeSplitBranch.h, add-only opt-in FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_SPLIT_BRANCH_LOAD (Load, inline
  GetBranch(long) from FableWin 02cfddf0); CLandscapeBackgroundTreeNode.h is r2's copy. ppid: PPID.txt.
- Table: delete the QAE StartTreeLoadTask / StartPatchLoadTask bindings (witness 00bf8030), the pointer-spelling LoadHeader -> 00bf7400 (witness
  00bf7b90) and the wrong-stream `?Load@CLandscapeBackgroundSubNodeSplitBranch@@QAEXAAVCDataInputStream@@@Z` (witness 00bf8030); add the
  CMemoryDataInputStream spelling -> 00bf7b90 (witness 00bf8030).
- Tracker: 00bf6530, 00bf65b0, 00bf7400 split_fixable -> agree_pdb; 00bf7b90 agree_unverified -> agree_pdb.
- Debt (not touched, 5-row cap): 0x00BF8030 / 0x00BF84C0 still bind older stand-ins: `?Alloc@CMovableResourcePool@@` -> 0x00BD9AF0 (AllocVirtual),
  `?g_pEngine@@3PAUCEngineGlobal@@A` -> 0x01436EA8 (GPLandscapeRenderer), `?ScalarDeletingDestructor@CLandscapeBackgroundLoadTask@@` (T3 nf314),
  `??1CDataStream`.
