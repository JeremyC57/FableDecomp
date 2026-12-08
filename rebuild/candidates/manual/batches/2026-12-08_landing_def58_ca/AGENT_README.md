# runs/ca (DEF58): the CTCInventory constructor 0x00590D32 onto engine/CTCInventory.h, and the self respells of its container callees

Answers PRIORITY def58's first line (Q57-1: "port 0x00590D32 onto engine/CTCInventory.h first") and the map ctor self 0x00593ED0.

| row | self before -> after | change |
|---|---|---|
| 0x00590D32 | `??0CTCInventory@@QAE@AAVCThing@@@Z` (unchanged; leaf line now given in full) | class port: the row-local model (CEditBoxList / CPODVector / CComponentByLongMap stand-ins, row-local CTCInventoryBase / CBase / CTCBase) replaced by engine/CTCInventory.h's complete class (PASS22) with 0x00589C55's opt-ins; NHeroInformationScreens_CBase.h ORIGINAL_MEMBERS_PASS22 (out-of-line CBase(), the 0x005CD2A6 form); CTCBase PEEKPLAYERMANAGER; container ctors / ~vector<CEnginePrimitiveHandle> as explicit-specialization declarations; resize(n) / resize(n,x) declared only. **No `#pragma optimize("y", off)`**: the size TU keeps the leaf's frame by itself (GOTCHAS NF419). New model test, same pass pattern. |
| 0x005931DA | made-up `?DoublyLinkedList_InitHead@@YIPAPAXPAPAXPAX1@Z` -> STLport `??0?$list@PAVCEditBox@NUISystem@@...@QAE@ABV?$allocator@PAVCEditBox@NUISystem@@@1@@Z` | explicit instantiation on fable_containers.h (LIST_BASE_CTOR_FORCEINLINE, the 0x005792BF form); agree_std |
| 0x00594DF4 | made-up `?ResetEntry@CTimedEntryArray_00594df4@@QAEXK@Z` -> `?resize@?$vector@VCFadeInFadeOutBase@@...@QAEXI@Z` (Ego_r + FableWin) | explicit instantiation (RESIZE_ONE_OUTOFLINE + RESIZE_VALUE_DECL_ONLY, CFadeInFadeOutBase HP26_CTOR) |
| 0x00593ED0 | made-up `?map@map_T_00593ed0@std@@QAEPAU12@XZ` -> `??0?$map@JPAVCComponent@NUISystem@@...@QAE@XZ` (FableWin.pdb 0x0214CFB4, one PDB) | the landed map<long,long> 0x004DF86C form (TREE_CTOR_DTOR_OUTOFLINE + TREE_DTOR_DECL_ONLY) |
| 0x00593A9D | made-up `?Queue_Init@ListNodeOwner_00593a9d@@QAEPAU1@KK@Z` -> STLport `??0?$_Rb_tree@J...@QAE@ABU?$less@J@1@ABV?$allocator@...@1@@Z` | explicit instantiation (TREE_CTOR_DTOR_OUTOFLINE); agree_std |
| 0x005932EA | made-up `?Alloc_24ByteStruct_19@@YIPAPAXPAPAXPAX1@Z` -> STLport `??0?$_Rb_tree_base@...@QAE@ABV?$allocator@...@1@@Z` | explicit instantiation; agree_std |

No header change. No `// Flags:` change (all rows /O2 /Oy /W3 + in-source pragmas; the ctor drops its `optimize("y", off)`, which is source, not catalog flags).
PassPattern: every test prints its row's existing pattern (`// Pass:` lines restate them); no new pattern.
Catalog relabels: relabel.tsv (5 lines; the grader's STANDIN_LEAF warnings).
No descriptive_names line (Q57-2: plain std:: spellings track agree_std; the map ctor and resize(n) are PDB spellings).
No T3_PULL: no T3 line's address / unit column names a row of this run (nf308 names 0x00590D32 only in reason text, unit 0x005BFF07;
nf295's unit is 0x00436560, which this run only re-binds from 0x00594DF4: one of its three stand-ins, SEntry_00594df4, goes).

## Table (TABLE_CHANGES.tsv): 7 deletes, 6 adds
**For account B** (a new row calling an old spelling no longer binds):
- `??0CEditBoxList@@QAE@ABU?$CAllocator@PAX@@@Z 005931da` -> `??0?$list@PAVCEditBox@NUISystem@@...@QAE@ABV?$allocator@PAVCEditBox@NUISystem@@@1@@Z`
- `??0CComponentByLongMap@@QAE@XZ 00593ed0` -> `??0?$map@JPAVCComponent@NUISystem@@...@QAE@XZ`
- `?reserve@?$CPODVector@J@@QAEXK@Z 004433f0` deleted (`?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXI@Z` already bound there)
- `?reserve@?$CPODVector@VCFadeInFadeOutBase@@@@QAEXK@Z 00594df4` -> `?resize@?$vector@VCFadeInFadeOutBase@@...@QAEXI@Z`
- `??0SEntry_00594df4@@QAE@XZ 00436560` deleted (`??0CFadeInFadeOutBase@@QAE@XZ` already bound there)
- `?Set@CArray_00594df4@@QAEXKABUSEntry_00594df4@@@Z 00594cee` -> `?resize@?$vector@VCFadeInFadeOutBase@@...@QAEXIABVCFadeInFadeOutBase@@@Z`
- `?ListNode_AllocateNode_00593a9d@@YGXK@Z 005932ea` -> `??0?$_Rb_tree_base@...@QAE@ABV?$allocator@...@1@@Z`
- new: `??0?$_Rb_tree@J...@QAE@ABU?$less@J@1@ABV?$allocator@...@1@@Z 00593a9d` (witness 0x00593ED0)
  (no delete: the main table has no line binding 0x00593A9D, and none with witness 0x00593ED0; HEAD's map ctor row bound nothing. The two
  deletes with no add, 004433f0 and 00436560, are covered above: each target already has its right spelling bound.)

## Gates (evidence/)
- Grades (GRADE_*): HEAD non-strict 6 / 6 RELOCATION_MATCH PASS; HEAD strict HEADER_POLICY (0x00590D32) + 5 LEAF_MISMATCH; new non-strict and
  strict (LANDVERIFY_STRICT_HEADERS + _LEAF, no overlay) 6 / 6 RELOCATION_MATCH PASS, no RELOC_IDENTITY. Warnings: STANDIN_LEAF (relabel.tsv),
  RELOC_NAME on the catalog labels of 0x00594DF4 / 0x00593A9D / 0x005932EA (respelt in this run).
- Leaf 0x00590D32: the `push ebp ; mov ebp,esp` / `leave` frame with no y-off pragma; 132 / 132 instructions.
- **Q57-1:** SYMEQ_G.txt: ??_GCTCInventory in the new 0x00590D32 object = 0x00589C55's = td's 0x00594CD2 (hash 71c66fe2c933, 11 insns; HEAD's
  ctor copy was 70dfd4f3b854, 14 insns, framed). PK_AFTER_TABLE.txt (pk_all `--addrs` with this run's adds + ??_G at 0x00594CD2): every
  object 0 NEQ; ??_GCTCInventory EQ at 0x00594CD2 in both 0x00590D32 and 0x00589C55 objects; the tree / tree-base ctor copies of 0x00593ED0's
  object EQ at 0x00593A9D / 0x005932EA. HEAD's ctor object had 3 NEQ (erase / resize<long> / ~vector<CEnginePrimitiveHandle> copies); the port
  emits none of them.
- pk_all v HEAD (pk_new_*): 0 NEQ on every object (gates.sh; GAINED lines are NOADDR STLport helpers and EQ copies).
- relsym: one UNDEF (0x00594DF4's two-argument resize, bound by this run's add). vftables bound at the retail address.
- **Object-level gate** (CENSUS_ca*.txt: 1,914 landed sources naming CEditBox / CFadeInFadeOutBase / CTCInventory / the map / the made-up
  spellings, catalog flags, 0 CLFAIL): no landed object defines the list ctor, resize(n), map ctor, tree ctor or tree-base ctor spellings
  (only this run's rows will); ??_GCTCInventory is defined by 0x00589C55 and HEAD's 0x00590D32 (replaced here; EQ after); the two-argument
  resize only by its own row 0x00594CEE. Positive control: the same census finds 0x00589C55's known ??_G. No RETAIL_DISCARDED.
- Tracker (TRACKER_trkrun_ca.txt): exactly the 7 moves of EXPECTED_MOVES.tsv; 0x00590D32 stays agree_pdb.
- Witness stage (stacked with td, WITNESS_*): 8 / 8 table lines reproduced, 0 rows with a missing other-spelling pair; control OK.
  Derived slot lines (WITNESS_SLOT_TABLE_CHANGES_derived_not_applied.tsv, 5): the same four CTCInventory self-flip conflicts the tc landing held
  (0x00582944 OnCreate / 0x005907A6 / 0x00591E5E / 0x00591E8C: QAE or made-up selves v the PDB UAE slot spellings, PRIORITY def58 queue) and
  `??_ECTCInventory@@UAEPAXI@Z 00594cd2` (the PDB slot alias of td's ??_G). Not applied: each would give a landed address a second spelling.
- ppcheck (worktree v repo include): same for all 12 files. PK_MAIN.txt: same verdicts against the main repo's bindings. orig/ = main repo
  files; every deleted line is still in the main repo's table.
- land_check pre stops at the claim line (expected); lcrest PASS (no T3 line / lock / claim names a row; orig equals HEAD).
