# runs/cb (DEF59): CTCIdleScheduler onto engine/CTCIdleScheduler.h, the implicit ~CTCIdleScheduler, and its two map families

**Lands on ruling Q59-1** (RULINGS_NEEDED.tsv): an add-only opt-in in engine/CTCIdleScheduler.h that drops the user-declared
`virtual ~CTCIdleScheduler()` under `FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR`. Without the macro the header preprocesses
identically (evidence/HDRCHECK2.txt: `default=same[880]`). Header copy: HEADERS/engine/CTCIdleScheduler.h (graded as overlay).

Answers PRIORITY def59 line 1 (Q58-1's untested discriminator) and the binder 0x004E3F3F that shares the `<EIdleStateGroup,long>` tree.

## Q58-1 answered: retail 0x004E3275 is the compiler-generated destructor
- Ego_r.pdb (field list 0x31A38) and FableWin.pdb (0x34701) both mark `~CTCIdleScheduler` as `public virtual compiler-generated`.
- With the declaration dropped, the TU that defines the constructor emits the implicit destructor as a COMDAT
  (evidence/E4_implicit_dtor.txt). It is 0x004E3275's exact shape: `~_Rb_tree` on +0x18, `~_Rb_tree` on +0x0C, then `jmp ~CTCBase`,
  **no vptr store**.
- The destructor stays virtual (it overrides `~CTCBase`), so the leaf is still `??1CTCIdleScheduler@@UAE@XZ`.
- Ego_r's tc_register.obj holds ??0 + vftable + ??_G + ??1 together. Hence the emitter is the constructor row 0x004E1537, and
  0x004E3275 / 0x004E3259 are thin rows of that file (the 0x00594CD2 pattern).

## Rows (11)
| row | self before -> after | form |
|---|---|---|
| 0x004E1537 | `??0CTCIdleScheduler@@QAE@AAVCThing@@@Z` (unchanged) | class port: the row-local model (CIdleStateMap / CIdleWeightMap stand-ins) replaced by engine/CTCIdleScheduler.h + the opt-in; STLP_MAP, FLASH_MAP_CTOR_DECL_PASS30, TREE_DTOR_DECL_ONLY; `optimize("s",on)`. Emits ??0 14 v 14, ??_G 11 v 11, ??1 9 v 9 |
| 0x004E3275 | made-up `??1CAggregate_004e3275@@QAE@XZ` -> `??1CTCIdleScheduler@@UAE@XZ` (both PDBs) | thin row: `#include` of the 0x004E1537 file |
| 0x004E3259 | made-up `?CTCIdleScheduler_ScalarDeletingDestructor@@YIPAXPAXHI@Z` -> `??_GCTCIdleScheduler@@UAEPAXI@Z` | thin row: same include |
| 0x004DD56C | `?OnReadFinished_13@@YIXPAUCActiveFile@@@Z` -> `??1?$_Rb_tree<EIdleStateGroup,pair<const EIdleStateGroup,CAIStateGroupBase*>,...>` | explicit instantiation (TREE_CLEAR_OUTOFLINE) |
| 0x004DD52B | `@OnReadFinished_12@4` -> `??1?$_Rb_tree<EIdleStateGroup,pair<const EIdleStateGroup,long>,...>` | explicit instantiation (TREE_CLEAR_OUTOFLINE) |
| 0x004DBC3A | `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z` -> `?clear@?$_Rb_tree<...CAIStateGroupBase*...>` | explicit `clear` (TREE_MERASE_DECL_ONLY; the landed 0x00593235 form) |
| 0x004DBBED | `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z` -> `?clear@?$_Rb_tree<...long...>` (already bound here, witness 0x004E62CA) | as 0x004DBC3A |
| 0x004DFAA7 | `?map@map_T_004dfaa7@std@@QAEPAU12@XZ` -> `??0?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@...@QAE@XZ` (FableWin) | explicit instantiation (0x00593ED0 form) |
| 0x004DD542 | `?TextureFormat_Handler_17@ListNodeOwner_004dd542@@QAEPAU1@KK@Z` -> STLport `_Rb_tree(const less&, const allocator&)` | explicit instantiation (0x00593A9D form) |
| 0x004DBC63 | `?Alloc_24ByteStruct_13@@YIPAPAXPAPAXPAX1@Z` -> STLport `_Rb_tree_base(const allocator&)` | explicit instantiation (0x005932EA form) |
| 0x004E3F3F | made-up `?CIdleSchedulerDef_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` -> `??_GCIdleSchedulerDef@@UAEPAXI@Z` | thin row of the landed, unchanged 0x004E3F21 ctor file (its ??_G = retail, 38 bytes) |

New sources only (no shadow of another landed file). The thin rows include `../src/compiled/00/4e/CTCIdleScheduler_CTCIdleScheduler_004e1537.cpp`,
which is this run's 0x004E1537 row once landed (graded through `$A/src/compiled`, a byte-identical copy), and the unchanged
`CIdleSchedulerDef_CIdleSchedulerDef_004e3f21.cpp`.

No `// Flags:` change (all rows: catalog /O2 /Oy /W3 plus in-source `optimize("s",on)`).
Tests: the existing tests (orig/*_test.cpp) pass unchanged; there are no new tests and no new pass patterns.
Catalog relabels: relabel.tsv (8 lines; they cover the grader's STANDIN_LEAF / RELOC_NAME warnings).
No descriptive_names line: the std:: spellings are agree_std (Q57-2). The PDB spellings are ~CTCIdleScheduler / ??_G (both PDBs) and
map<EIdle,CAI*>::map (FableWin).

## Table (TABLE_CHANGES.tsv): 9 deletes, 10 adds. For account B, the respelt reloc_bindings lines:
- `??0CIdleStateMap@@QAE@XZ 004dfaa7` -> `??0?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@...@QAE@XZ` (witness 0x004E1537)
- `??0CIdleWeightMap@@QAE@XZ 004dfa89` is deleted. The std `??0?$map@W4EIdleStateGroup@@J...@QAE@XZ` is already bound there (witness 0x004E3F21).
- `??1CMember_004dd52b@@QAE@XZ 004dd52b` and `?DestructMember_004dd52b@@YIXPAX@Z 004dd52b` -> the `<EIdle,long>` `~_Rb_tree` (witnesses 0x004E3275 / 0x004E3F3F)
- `??1CMember_004dd56c@@QAE@XZ 004dd56c` -> the `<EIdle,CAI*>` `~_Rb_tree` (witness 0x004E3275)
- `?CTCIdleScheduler_Destruct@@YIXPAX@Z 004e3275` -> `??1CTCIdleScheduler@@UAE@XZ` (witness 0x004E3259)
- `?CActiveFile_helper_004dbc3a@@YIXPAUCActiveFile@@@Z 004dbc3a` -> clear<CAI*> (witness 0x004DD56C)
- `@AF_helper@4 004dbbed` is deleted. clear<EIdle,long> is already bound at 0x004DBBED (witness 0x004E62CA).
- `?ListNode_AllocateNode_004dd542@@YGXK@Z 004dbc63` -> `_Rb_tree_base<CAI*>(const allocator&)` (witness 0x004DD542)
- new: tree ctor `<CAI*>` -> 004dd542 (witness 0x004DFAA7); `_M_erase<CAI*>` -> 004da468 (witness 0x004DBC3A) and `_M_erase<long>` -> 004da43b
  (witness 0x004DBBED). Each of these equals the target's landed self. The made-up `?_M_erase@CIdleStateMap@@...` -> 004da468 (witness
  0x008018B0) stays: it is outside this run.
Unchanged: `??_7CTCIdleScheduler@@6B@ 012426c4` and `?Clear@CTCIdleScheduler@@QAEXXZ 008018b0` (witness 0x004E1537).

## Checked against the main checkout (read-only, after the mid-session landing)
- orig/ = main's landed sources and tests (28 / 28 files cmp-equal).
- engine/CTCIdleScheduler.h and stlport/fable_map.h: worktree = main.
- Deletes: all 9 lines are still in main's reloc_bindings.tsv.
- Adds: none is bound in main to another target.
- Landed sources naming EIdleStateGroup / CTCIdleScheduler / CIdleSchedulerDef: main = worktree (74 files). CTCIdleScheduler.h
  includers: the same.
- Witness enumeration (the witness stage, wit.sh, was not run: the lvw trees are deleted). Every main table line whose witness is a row
  of cb or cd is either deleted by TABLE_CHANGES or one of the two "unchanged" lines (`??_7CTCIdleScheduler@@6B@`, `?Clear@CTCIdleScheduler@@QAEXXZ`).
  The lines that bind a row address from outside witnesses (`??0CTCIdleScheduler...` 004e1537 / 004e323c, clear<long> 004dbbed / 004e62ca,
  map<long> ctor 004dfa89 / 004e3f21) equal the new selves.
- land_check / lcrest: not run (orig = main checked by cmp above).

## Gates (evidence/)
- **Grades** (GRADE_*):
  - HEAD non-strict: 11 / 11 RELOCATION_MATCH PASS.
  - HEAD strict: HEADER_POLICY on 0x004E1537 / 0x004E3275 / 0x004DD56C / 0x004DD52B, LEAF_MISMATCH on the other 7.
  - New, non-strict and strict (LANDVERIFY_STRICT_HEADERS + _LEAF, overlay HEADERS/): 11 / 11 RELOCATION_MATCH PASS.
  - Warnings left: STANDIN_LEAF / RELOC_NAME catalog labels, all handled by relabel.tsv.
- **relsym** (RELSYM.txt): 2 UNDEF, the two `_M_erase` spellings, which are bound by this run's add lines (each = the target's self).
  vftables bound at the retail address.
- **pk_all v HEAD** (GATES.txt, pk_new_*): 0 new NEQ on every object. GAINED lines are NOADDR STLport helpers plus EQ copies; the ctor TU's
  copies of ??_G / ??1 are EQ at 0x004E3259 / 0x004E3275.
- **Object-level gate** (CENSUS_cb.txt over 182 landed sources naming EIdleStateGroup / CTCIdleScheduler / CIdleSchedulerDef or the
  made-up spellings; 0 CLFAIL):
  - Definers of the 13 spellings (census_syms: CENSUS_cb_syms.txt): 0x004E3F21 (~_Rb_tree<long>, clear<long>, ??_GCIdleSchedulerDef,
    _M_erase<long>), 0x004E610D (clear<long>, _M_erase<long>), the two _M_erase rows (their own selves) and HEAD 0x004E1537 (??0, ??_G).
  - With every add / self of this run simulated (`pk_all --addrs`, PK_AFTER_addrs.tsv; census/PK_AFTER_*.tsv), every definer is
    **0 NEQ**: 0x004E3F21 7 EQ (incl. 0x004DD52B, 0x004DBBED, 0x004E3F3F, 0x004DA43B), 0x004E610D 2 EQ, 0x004E1537 1 EQ.
  - No RETAIL_DISCARDED.
  - (The first census run had 182 CLFAIL from the wine-pipe trap; it was rerun after `wine cmd /c exit`.)
- **hdrcheck2** (HDRCHECK2.txt): CTCIdleScheduler.h default=same, opt-in DIFF only. Direct and transitive includers are listed in Q59-1.
- **Tracker**: TRACKER.txt (plain) and TRACKER_relabel.txt (relabel.tsv applied); EXPECTED_MOVES.tsv.

## To land
1. Q59-1 ruling.
2. This run (one batch: the binder 0x004E3275 and the tree selves must flip together; 0x004E3F3F rebinds 0x004DD52B in the same table edit).
3. runs/cd (the `<EIdle,long>` ctor family, independent of cb's table lines but the same family).
4. runs/cc (new ~map rows; their jump targets 0x004DD52B / 0x004DD56C are bound by this run's selves and add lines).
