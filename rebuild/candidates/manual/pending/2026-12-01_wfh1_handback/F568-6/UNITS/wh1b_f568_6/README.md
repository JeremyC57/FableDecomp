# Unit wh1b_f568_6 = F568-6, part 1 (WH1B, workflow wfh1; HEAD 53ae959c97; tracker base = own sandbox base at that HEAD, 0 differences from g2/post_trk)

One row, one unit. 0x00BDC180 CEngineLandscapeMap::UpdateBackgroundLOD keeps its self and its body; the candidates header's local
block-manager and tree-node models give way to the engine headers' classes, so five callees bind their Ego_r + FableWin spellings.
Two of the item's four targets close (0x00BE04F0, 0x00BF6E20); 0x00BE06B0 narrows; 0x00BF6F80 / 0x00BF7400 now carry the PDB spelling from
this binder. The other two targets (0x00BF62E0 operator new, 0x00BDC000) are NOT in this unit: they need a ruling (RULINGS_NEEDED.tsv
RF568-6-1 / RF568-6-2 at the top of the WH1B folder); the row's `AllocateLandscapeBackgroundTreeNode` / `ReleaseFileBlockLoad()` lines are
character-for-character HEAD's.

## Row
- **0x00BDC180** self `?UpdateBackgroundLOD@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@AAVCLandscapeGPUUpdateQueue@@N_N@Z` (unchanged;
  Ego_r 0x009B4A80, in both PDB sets). Source edits: `#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_LOD_ENGINE_CLASSES` + its comment, and
  `BankFileList_RemoveFinished()` -> `DeleteUnusedBlocks()`. No `// Leaf:` line at HEAD or new (the payload leaf `UpdateBackgroundLOD`
  is unchanged; the graded symbol is the self, defined in the new object).
- Callees respelled (all Ego_r + FableWin; ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv):
  - 0x00BE04F0 `?BankFileList_RemoveFinished@..` -> `?DeleteUnusedBlocks@CEngineStaticMapFileBlockManager@@QAEXXZ` (Ego_r 0x00A41ED0 / FableWin 0x02DF6340; the target's self)
  - 0x00BF6E20 `??0..@@QAE@PAVCEngineLandscapeMap@@PAXJ@Z` -> `??0CLandscapeBackgroundTreeNode@@QAE@PAVCEngineLandscapeMap@@PAV0@J@Z` (0x00A3E4F0 / 0x02DE0170; the target's self)
  - 0x00BE06B0 `?AddRequest@..@@QAEXJK_N@Z` -> `?AddRequest@CEngineStaticMapFileBlockManager@@QAEXJJ_N@Z` (0x00A42010 / 0x02DF68C0; the target's self)
  - 0x00BF6F80 `?BuildDefaultSection@..@@QAEXKKKK@Z` -> `?BuildDefaultSection@CLandscapeBackgroundTreeNode@@QAEXJJJJ@Z` (0x00A3E650 / 0x02DE1590; target self is GGGG: T3 split, not this unit's)
  - 0x00BF7400 `?LoadHeader@..@@QAEXAAVCMemoryDataInputStream@@@Z` -> `?LoadHeader@CLandscapeBackgroundTreeNode@@QAEXAAVCDataInputStream@@@Z` (0x00A3EDD0 / 0x02DE0670; the 0x00BF7400 row defines it: link)
  - unchanged: IsBlockLoaded / GetBlockData (const, the targets' selves), UpdateStaticLOD, the stream ctor / ~CDataStream, and the two held lines.
- Test: edited (tests/00bdc180_test.cpp): the new opt-in, stubs in the PDB spellings, the manager and the existing node in static storage
  (the engine manager owns a map; the engine node is polymorphic, so the stub ctor also defines RelocateData / FreeableResourceFreeBlock /
  CMovableResource::CanRelocateData / Verify, all `abort()`). PASS in both vland modes.

## Headers (HEADERS/, HEADERS_wh1b_f568_6.diff against the current repo copies; add-only: 0 lines removed, 77 added; three new macro names, unused before (grep rebuild/ tools/))
- engine/CEngineStaticMapFileBlockManager.h `FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_DELETEUNUSEDBLOCKS`: `void DeleteUnusedBlocks();` (declaration only).
- engine/CLandscapeBackgroundTreeNode.h `FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD` (PASS22 branch only, sizeof 0xE8):
  forwards `class CDataInputStream; class CEngineStaticMapFileBlockManager; enum LS_LOADING_STATUS;` and declares the ctor
  `(CEngineLandscapeMap*, CLandscapeBackgroundTreeNode*, long)`, `BuildDefaultSection(long,long,long,long)`, `LoadHeader(CDataInputStream&)`,
  `UpdateStaticLOD(double, bool, CEngineStaticMapFileBlockManager*)`; when GETEDGESTRIP is not also defined it repeats that opt-in's two
  private override declarations (RelocateData, FreeableResourceFreeBlock) so the class is not abstract. The item's
  `operator new(size_t, CMovableResource*)` is NOT added here (it hides the global placement new the row still uses; it belongs with RF568-6-2).
- candidates/landscape_background_lod_compiled.h `FABLE_RETAIL_LANDSCAPE_BACKGROUND_LOD_ENGINE_CLASSES` (its only includer is 0x00BDC180 + test):
  `#ifdef` / `#else` / `#endif` around the two local models; the opt-in branch defines the engine opt-ins (ADDREQUEST, ISBLOCKLOADED,
  GETBLOCKDATA_CONST, DELETEUNUSEDBLOCKS; C3DVECTOR, C3DBOUNDINGBOX, CMOVABLERESOURCE, SUB_NODE_BASE, SUB_NODE_BASE_PASS22_ISPATCH,
  BACKGROUND_PATCH, TREE_NODE_PASS22, TREE_NODE_UPDATEBACKGROUNDLOD) and includes the two engine headers. The local CEngineMap /
  CEngineLandscapeMap / LS_LOADING_STATUS / CLandscapeGPUUpdateQueue models are unchanged (HEAD's views; DEBT.tsv).
- pin_asserts (evidence/pin_asserts.txt): pinned 0 (every assert in the three headers is already FABLE_STATIC_ASSERT_AT).
- No new header: the RHP37-3 census does not apply.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only): HEAD RELOCATION_MATCH PASS ns + strict; new RELOCATION_MATCH
  PASS ns + strict. 0 SHARED_HEADER / HEADER_POLICY lines either side. RELOC_NAME warns 2 -> 1 (left: the held 0x00BF62E0 allocator).
  (A first new-side run with the HEAD test was LINK_FAIL: the test stubbed the old spellings; hence the edited test.)
- **objects** (objcmp/, syms/; vland's ns objects): leaf raw-equal and masked-equal 327 / 327; defined symbols identical HEAD v new; the
  only symbol-table differences are the five undefined callee spellings (syms/00bdc180_diff.txt). No `??_7` / `??_G` / `??_E` / `??_R` in
  either object (no vftable probe needed).
- **.drectve** (drectve.txt): EQUAL.
- **pk** (pk/; repo pk_all --leaf=<self> --tsv --merge-anon --fold-eg): `# leaf` names the self both sides; HEAD and new identical: `??2@YAPAXIPAX@Z`
  EQ, `??1CDataInputStream@@UAE@XZ` NEQ at 0x00993B10 (leafref n, reach n; HEAD has it too: debt, the T3 nf422 table line), `??1CMemoryDataInputStream`
  NOADDR. No gained copy.
- **layout** (layout/spec_wh1b.tsv, LAYMOVE_wh1b.tsv; committed laymove.py r3 with --new-inc = the overlay mirror): 17 SAME_OFFSET, 1 DIFF.
  CEngineLandscapeMap sizeof 96 and all ten fields the row reads, CEngineMap sizeof + EdgeHeightFile / BackgroundWidth / BackgroundHeight,
  CLandscapeBackgroundTreeNode sizeof 232 = 232 (the row's `0xE8` allocation), CMemoryDataInputStream 28 = 28: SAME_OFFSET.
  The DIFF is CEngineStaticMapFileBlockManager sizeof 1 -> 20: HEAD's local model was a declarations-only class (no data members); the row
  touches the manager only through the `CEngineStaticMapFileBlockManager*` at CEngineLandscapeMap +0x20 (five calls; no object, no member
  read, no sizeof), and 20 is the engine header's asserted size (FABLE_STATIC_ASSERT_AT(26, sizeof == 20)). Leaf raw-equal. This is NF531-2's
  case (a row-local view truncated short of the header class becomes that class when the header size is asserted, no touched member moves
  and no row depends on sizeof), as NF533-3 landed 0x00A66B60's view growing to CMouse's asserted size. RHP37-1's equal-sizeof shortcut does not
  apply (the pair is unequal), so NF531-2's own three conditions decide, and all three hold (the row has no `new`, copy or array of the
  manager; the only `new` is the tree node's 0xE8, whose pair is equal).
- **definer link** (link/; expectation stated in tools/job_d.sh before the run): callee rows 0x00BE06B0 0x00BE0480 0x00BF62E0 0x00BF6E20
  0x00BE04C0 0x00BF7400 0x00BDC000 0x00BF6F80 0x00BF8810 0x00BE04F0 (HEAD sources) + HEAD v new 0x00BDC180: duplicates 0 -> 0, added 0.
  Control (+ a planted second copy of the new object): added exactly 1, the self, as stated. Unresolved 44 -> 40: the new set resolves
  the ctor, AddRequest, DeleteUnusedBlocks and LoadHeader (0x00BF7400 defines the PDB LoadHeader); BuildDefaultSection JJJJ stays
  unresolved as KKKK was (0x00BF6F80 defines GGGG) (link/unresolved_counts.txt).
- **callee pairs** (callee/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included): same 14 offsets both sides;
  differential = exactly the five respells; absolute: SELF_EQ for 0x00BF6E20 / 0x00BE06B0 / 0x00BE04F0 (and the unchanged IsBlockLoaded /
  GetBlockData / stream ctor / ~CDataStream); SELF_NE 0x00BF6F80 (self GGGG, not PDB), 0x00BF7400 / 0x00BF8810 (tracker self empty),
  0x00BF62E0 / 0x00BDC000 (held lines, unchanged from HEAD).
- **name_gate** (ng/): FAIL(5) -> FAIL(1); the one left is the held 0x00BF62E0 RELOC_NAME line (HEAD has it).
- **table** (table/derive.txt; TABLE_CHANGES.tsv; apply_table_dry.txt): of the 10 lines witnessed by 00bdc180, 5 reproduce and 5 do not.
  3 delete (ctor, AddRequest, BankFileList: the new pair is already tabled under 00bf8c80 / 00bf6530 / 00bdc3c0, NF517) and 2 replace
  (BuildDefaultSection, LoadHeader: new pair in no line; same target, same witness). apply_table --dry: delete 3, replace 2, misses 0,
  multi-target 21 -> 21. HAND_TABLE_CHANGES.tsv: none (dry 0, 21 -> 21).
- **old-spelling census** (census/old_spellings.txt): each of the five dropped spellings is bound only by 0x00BDC180 in the tracker base
  and by no landed object after the unit; text census: only the HEAD 0x00BDC180 source + test and the candidates header (single includer).
  The new spellings are each target's PDB self or are bound only by this row (RHP14-5: no header inline body binds them).
- **includers** (includers/; hclosure over the 3 headers: 75 + 9 + 1 rows, union 76): equiv_check real tree 0 / 76 differ; token tree
  (a planted `int HP31_TOKEN_n;` in each of the 3 edited headers) flags 46 / 76, exactly the 46 rows whose source or test opens one of the
  headers (equiv/noflag_why_*.txt, gcc cpp -H; the other 30 reach them only through conditional paths: NOT_INCLUDED in all three).
  Sample HEAD v overlay (includers/sample_objeq.txt; sibling opt-in definers first: 0x00B42530 SETBANKFILEENTRY, 0x00BE0400 RELEASEREQUEST,
  0x00BE0480 ISBLOCKLOADED, 0x00BE04C0 GETBLOCKDATA_CONST, 0x00BE06B0 ADDREQUEST, 0x00BDC020 / 0x00BF6D10 FLAT_TESSELATION_RELOCATION,
  0x00BE6880 PASS22 + PASS28, 0x00BF6930 PASS22 + GETEDGESTRIP, 0x00BF7BC0 PASS22; then 0x00BF6D50, 0x00B6DF90, 0x00B41A80): 13 / 13
  SYMS_EQUAL SECTIONS_EQUAL.
- **hash-keyed lists** (hashlists.txt): 0 lines for 00bdc180.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, evidence/t3_grep.txt over the row and all 13 relocation targets): nf311 1233 (0x00BE06B0, binder
  0x00bdc180 AddRequest JK_N) closed, answered by this unit. rename1 2079 names 0x00BDC180 in column 2: pull_and_restore (the self does not
  change). nf374 2943 (0x00BE04F0, other binders), nf300 512 (0x00BF6F80 in column 4 only), nf422 3262 (0x00993B10 in column 4 only):
  pull_and_restore / not answered.
- **tracker** (tracker/, EXPECT.txt written first; own sandbox base = g2 base, 0 differences): agree_pdb 32,685 -> 32,687, split_unknown
  6,198 -> 6,196, split_fixable 3,768 = 3,768. Status moves = EXPECTED_MOVES.tsv (4 lines): 00be04f0 and 00bf6e20 split_fixable -> agree_pdb
  (n 2 -> 1); 00bf6f80 and 00bf7400 split_unknown -> split_fixable, n 2 = 2. Not a status move (so not in EXPECTED_MOVES.tsv, which land_check
  compares by status): 00be06b0 split_fixable n 3 -> 2 (narrowed). 0 NEW_SPLIT (trkdiff.txt). Against
  EXPECT.txt: 00bf7400 moved as allowed; 00bf6f80 also moved split_unknown -> split_fixable (EXPECT said it would stay split_unknown):
  the binder's spelling is now the PDB one, the landed self (GGGG) is not; same n, not a new split.
- **land_check pre** (land_check_pre_rundir.txt): screen OK; stops at holds only because the wfh1 claim line is still `claimed`.

## Locks / landing
Lock 00bdc180 (WH1B) taken at HEAD with the marker absent; released at hand-back. orig/ (source + test) and the header base cmp-equal to
the repo before hand-back. Lands: rows/00bdc180.cpp, tests/00bdc180_test.cpp, HEADERS_wh1b_f568_6.diff, TABLE_CHANGES.tsv (3 delete,
2 replace), SELF_SYMBOLS.tsv (unchanged self), T3 close nf311 1233 (pull and restore rename1 2079 around the landing).
