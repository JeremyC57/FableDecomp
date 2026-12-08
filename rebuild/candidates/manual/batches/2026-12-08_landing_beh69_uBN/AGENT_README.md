# BEH69 run uBN (land_scripted): account B's name fixes acctB_b12b (6 row ports + respells), with 0x00668B80 / 0x00F3C990 handled apart
| row | old self | new self | sources | form |
|---|---|---|---|---|
| 0x006F09D0 | ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z (a 0x00436900 clone; free fastcall on a local TreeList) | ??1?$_List_base@PAVCThingCreatureBase@@V?$allocator@PAVCThingCreatureBase@@@std@@@std@@QAE@XZ | STLport 4.6 spelling (agree_std, as landed 0x004AB420); bound here (witness 0x007C36A0); B12B 0x0078FD60's copy byte-EQ | 0x004AB420's form on stlport/fable_containers.h |
| 0x00792240 | ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z | ??1?$_List_base@PAVCThingObject@@V?$allocator@PAVCThingObject@@@std@@@std@@QAE@XZ | STLport spelling; bound here (witness 0x0091B010); FableWin CAIStateGroup_GameMaster::GetSeat 0x02BCE4A0 destroys a list<CThingObject*> (4 calls of ~list<CThingObject*>); B12B copy byte-EQ | as 0x006F09D0 |
| 0x0078E3F0 | ?Increment@CRetailTreeIterator@@QAEAAU1@XZ (one stand-in over 24 addresses) | ??E?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Nonconst_traits@...@2@@std@@QAEAAU01@XZ | STLport _tree.h spelling; bound here (witness 0x00792C40); engine/CTCDivineWrath.h map LastFrameCreaturesHit | 0x008010D0's form (FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE) + engine/CThing.h / CTCDivineWrath.h (0x007935D0's preamble) |
| 0x00793A00 | ?Increment@CRetailTreeIterator@@QAEAAU1@XZ | the CTCUnholyPower twin | bound here (witness 0x00797F40) | as 0x0078E3F0 (0x00798410's preamble) |
| 0x007926C0 | ?RBTree_AllocateNode@@YIPAPAXPAPAXPAX1@Z | ??0?$list@PAVCThingObject@@V?$allocator@PAVCThingObject@@@std@@@std@@QAE@ABV?$allocator@PAVCThingObject@@@1@@Z | STLport spelling; bound here (witness 0x0078FD60); FableWin GetSeat constructs list<CThingObject*> | 0x005931DA's form at /O2 (no optimize("s")) |
| 0x0078E5B0 | ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@ABV0@@Z (the copy ctor; also 0x006EF410's self) | ??$?0VCThingCreatureBase@@@?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@AAV0@@Z | Ego_r + FableWin name sets (FableWin 0x025206A0); bound here (witness 0x0078FD60) | engine/CIntelligentPointer.h CONVERT_MUTABLE_OUTOFLINE (existing declaration), out-of-line template body in the row |
- **0x0078E5B0 is not an ICF fold.** Retail 0x0078FD60 calls both 0x0078E5B0 and 0x006EF410 (once each); the two COMDATs have identical 37 bytes but
  survived the link at two addresses, so they are two members: the template ctor here (FableWin's FrameUpdate calls only it) and the copy ctor at
  0x006EF410 (witness 0x007A1B20). FableWin.pdb names both (0x025206A0 / 0x018F05F0); Ego_r.pdb only the template one. 0x006EF410 keeps its self.
- **0x00668B80 is not in this run** (RULINGS_NEEDED RN69-1): the row exists (Leaf `??4CIntelligentPointer@@QAEAAV0@AAV0@@Z`, a local non-template
  class; HEAD strict: HEADER_POLICY / SHARED_HEADER_AVAILABLE) but has no self_symbols line. Only its catalog label is relabelled here (relabel.tsv,
  per the brief); the port (RELOCATION_MATCH strict, engine/CIntelligentPointer.h ASSIGN_OUTOFLINE) rides with the binder run uBB.
- **0x00F3C990 is not touched**: it is in UNMATCHED_ROWS.tsv (reserved acctB B12A). Its label proposal is RULINGS_NEEDED RN69-2.
- relabel.tsv: 7 catalog labels (the 6 rows + 0x00668B80), the landed STL/template label convention (0x004AB420, 0x005931DA, 0x008010D0, 0x0048BD20).
- Tests: HEAD's (unchanged; all standalone).
- File renames for the coordinator's rename step (stand-in file names):
  `00/6f/CGuiControlTreePane_SortTreeRecursively_006f09d0.cpp` -> `00/6f/stdListbaseCThingCreatureBase_Listbase_006f09d0.cpp`;
  `00/79/stdlist_list_00792240.cpp` -> `00/79/stdListbaseCThingObject_Listbase_00792240.cpp`;
  `00/78/CRetailTreeIterator_Increment_0078e3f0.cpp` -> `00/78/stdRbtreeiterator_operator_0078e3f0.cpp`;
  `00/79/CRetailTreeIterator_Increment_00793a00.cpp` -> `00/79/stdRbtreeiterator_operator_00793a00.cpp`;
  `00/79/global_RBTreeAllocateNode_007926c0.cpp` -> `00/79/stdlistCThingObject_list_007926c0.cpp` (each with its `_test.cpp`).
## Gates
- vland --recheck-landed, strict headers + strict leaf, no overlay: 4 RELOCATION_MATCH + 2 MATCH, all PASS (logs/vland_strict.log). HEAD strict: all six
  LEAF_MISMATCH / HEADER_POLICY (logs/vland_head_strict.log).
- One WARN: STANDIN_LEAF on 0x0078E5B0. A tool limit: standin_leaf.sym_mc decodes `??$?0` as "operator" (not ctor) and msvc_demangle gives no
  template name, so every member-template ctor warns (the landed 0x0091F990 spelling warns the same way). Non-blocking by the module's own rule.
- pk_all against HEAD bindings (PK_post.tsv): no NEQ except `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` in the two iterator
  objects (leaf=n, reach=n; 0x004292C0 is the /Os owner). symeq: b22f7b6ac0d6 in both new objects = the copy HEAD's landed 0x008010D0 and 0x00801200
  objects already emit (the RN67-2 case).
- vtgate2 GATE2 OK. land_check pre (no claim): PASS (logs/REPORT_pre_noclaim.md).
- Tracker (trksim2, EXPECTED_MOVES.tsv): 5 moves. 0x00792240 stays split_unknown (binder `??1?$CStlList@PAVCThing@@@@QAE@XZ`, witness 0x0094CB40,
  NAME_FIXES) and 0x00668B80 stays split_fixable (binder `N_00668b60`, witness 0x0094BCA0: run uBB).
- TABLE_CHANGES: none. reloc_bindings lines deleted or respelt: none. T3 lines: none name these addresses.
- Witness (witsim.sh: witness501s pre / one / derive / control, compile-only): rows with a missing pair 0; derived add lines 0 (no DERIVED_TABLE_CHANGES_proposed.tsv). wsweep: 0 missing (logs/wsweep.txt).
