# runs/tc (DEF57): T3 nf334's 0x00589C55 class port (~CTCInventory onto engine/CTCInventory.h) + the self of its list member's ~_List_base

**Replaces DEF56's held run tb** (`pending/2026-12-06_alloc_factories/held_def56_tb/`, Q56-1): tb changed only the two map members; this run
ports the whole destructor onto the shared class, which is the work nf334's 0x00589C55 line names, so the line is pulled (T3_PULL.tsv).

| row | self | change |
|---|---|---|
| 0x00589C55 | `??1CTCInventory@@UAE@XZ` (unchanged; the `// Leaf:` line now gives it in full) | **class port**: engine/CTCInventory.h complete class (`FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22`, Ego_r member types on the shared STLport containers), NInventory_CTCInventoryBase.h (`_VTABLE`, `_LIFETIMES`, `_ONINITIALACTIVATE`), NHeroInformationScreens_CBase.h (`_PASS22_DTOR`), the landed 0x005F3CFE / 0x005CD2FE destructor form. The body is retail's two calls; the compiler emits the member destructors, CBase's table restore and the tail jump. The row-local model (CPODVector, CEditBoxList, CRetailHandleVector, CComponentByLongMap, flat CTCInventoryBase / CBase / CFadeInFadeOutBase / CRightHandedSet) is gone |
| 0x005931F5 | `??1list_T_005931f5@std@@QAE@XZ` (made-up) -> `??1?$_List_base@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ` | the STLport list<NUISystem::CEditBox*> base destructor, explicit instantiation on stlport/fable_containers.h (clear out of line), /Os (the DEF56 ta form). Descriptive line (std:: not carved). relabel.tsv |

Callee spellings of 0x00589C55 (read from the object's relocations):
- 0x005D9320: `?ClearCachedDefs@CTCInventoryItem@@SIXXZ` (Ego_r 0x0055A280 + FableWin 0x01E04120, public static __fastcall; the landed self).
  New add-only opt-in `FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS` in engine/CTCInventoryItem.h (HEADERS/).
- 0x00593AC7: the map tree's `~_Rb_tree` (DEF56 ta's self) via `FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY` (no copy emitted).
- 0x005931F5: `~_List_base<CEditBox*>` (this run's second row). The object also emits the implicit `~list` as `jmp ~_List_base` (NOADDR):
  retail's unreferenced 0x00593A08 `jmp 0x005931F5` (no manifest row).
- 0x00440C40: `??1?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@XZ`, already bound there (witness
  0x0057846F). An explicit-specialization declaration in the row keeps it out of line with no copy (retail's body is /O2; the 0x005F3CFE form).
- vector<long> / vector<CFadeInFadeOutBase> expand inline (`if (start) free(start)`), as retail; the emitted ~vector<long> COMDAT is pk EQ at
  its bound 0x00CD2D0B.

## Table (TABLE_CHANGES.tsv: 4 deletes, 3 adds; every line witness 0x00589C55)
- delete `??1CComponentByLongMap@@QAE@XZ 00593ac7`, add the `~_Rb_tree` spelling there.
- delete `??1CEditBoxList@@QAE@XZ 005931f5`, add the `~_List_base<CEditBox*>` spelling there.
- delete `??1CRetailHandleVector@@QAE@XZ 00440c40` (the called spelling is already bound there: no add).
- delete `?ClearCachedDefs_005d9320@CTCInventory@@QAEXXZ 005d9320`, add `?ClearCachedDefs@CTCInventoryItem@@SIXXZ` there.
- The vftable lines `??_7CTCInventory@@6B...` (0x01250DE4 / 0x01250DD0) and `?ClosePCInventory@CTCInventory@@QAEX_N@Z` are unchanged.
- Witness stage: 6 / 6 table lines reproduced, no missing pair, no derived add line. 59 HP26 slot lines derived from the two CTCInventory tables
  (evidence/WITNESS_SLOT_TABLE_CHANGES_derived_not_applied.tsv): not applied (landing practice; the coordinator decides, as for DEF46 sd).

## Header
engine/CTCInventoryItem.h, add-only (`FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS`, one static declaration). Not in DEF56's named set and
not in BEH67's (HEADER_REQUESTS.tsv). hdrcheck2: CHANGED, `default=same` and `=same` for all 42 macros (evidence/HDRCHECK2.txt). Preprocess
compare of all 188 landed rows / tests naming the header, with and without the overlay: 0 differ (evidence/INCLUDERS_PP.txt).

## Gates (evidence/)
- Grades (strict headers + strict leaf, and non-strict), HEAD v new:
  - 0x00589C55: non-strict RELOCATION_MATCH PASS both; strict HEADER_POLICY (SHARED_HEADER_AVAILABLE CFadeInFadeOutBase, CRightHandedSet,
    CTCInventory) -> **RELOCATION_MATCH PASS**. The test is a new model test (`// Pass: 00589c55_TEST PASS`, same pattern as the catalog):
    the shared-header class needs every CTCInventory virtual at link.
  - 0x005931F5: non-strict RELOCATION_MATCH PASS both; strict LEAF_MISMATCH -> RELOCATION_MATCH PASS. New test, same pass pattern.
  - Warnings left: STANDIN_LEAF / RELOC_NAME on 0x005931F5's catalog label (`std::list<T_005931f5>::~list`): relabel.tsv fixes it.
- relsym: 1 problem, the `~_Rb_tree` UNDEF: bound by this run's own add line (DEF56 ta's self; not in SELF_SYMBOLS because this run does not
  define it). HEAD's CBase problem (`??_GCBase` undefined) is gone.
- ppcheck: 4 same.
- vtgate2 / vtmi (VTGATE2.txt, VTMI_new.txt): HEAD GATE2 BAD (1-slot model tables). New: ??_7CBase 0x0123A3E0 (4 slots) OK, the secondary
  0x01250DD0 (4 slots) OK, the primary 0x01250DE4 (88 slots) 84 OK + slot 0 `??_E` -> 0x00594CD2 `??_G bytes EQ (28)`, and 4 BAD where the
  slot relocates to the PDB spelling (both PDBs) but the target row's landed self is another spelling: slot 4 0x00582944 `?OnCreate@CTCInventory@@UAEXXZ`
  (self QAE), slot 26 0x00591E8C `?GlobalUpdate@CTCInventory@@UAEX_N@Z` (self QAE), slot 77 0x005907A6 `?ConstructScreen@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z`
  (self `_CTCInventory_ConstructScreen`), slot 87 0x00591E5E `?ConstructScreenPC@...@UAE...` (self QAE, made-up types). Every slot relocates to a
  PDB / bound / landed name (beh8_b1 ruling 9); the 4 selves are NAME_FIXES lines.
- pk_all v HEAD: 0x00589C55 6 NOADDR -> 2 EQ / 25 NOADDR, no NEQ (EQ: `~_List_base<CEditBox*>` at 0x005931F5, `~vector<long>` at 0x00CD2D0B).
  0x005931F5: 0 -> 3 NOADDR (allocator helpers), no NEQ.
- Object-level gate (CENSUS_tc*.txt, 167 sources: every row naming CTCInventory.h, CEditBox, ClearCachedDefs or the made-up spellings; 0 CLFAIL):
  no landed object defines `~_List_base<CEditBox*>` or `~list<CEditBox*>`; `?ClearCachedDefs@CTCInventoryItem@@SIXXZ` is defined only by its
  own row 0x005D9320 (positive control). After this run the `~_List_base` definers are this run's two objects, symeq-identical
  (SYMEQ_tc.txt). No RETAIL_DISCARDED. `??_GCTCInventory` (unbound, NOADDR): the new object's copy is symeq-identical to HEAD's 0x00589C55
  copy; the ctor 0x00590D32's object has a different 14-instruction copy (HEAD, unchanged, unbound).
- Tracker (TRACKER_trkrun_tc.txt, descriptive line simulated): exactly the 3 moves in EXPECTED_MOVES.tsv.
- land_check pre (stock): see evidence/land_check_pre.txt (stops at the claim line); lcrest with `REL=nf334` (simulates the T3 pull): PASS.

## To land
1. Pull the nf334 0x00589C55 line (T3_PULL.tsv, present once in the queue).
2. Copy HEADERS/engine/CTCInventoryItem.h.
3. pre, land (rows before TABLE_CHANGES), TABLE_CHANGES, relabel, DESCRIPTIVE_NAMES line.
4. Run td (0x00594CD2, a thin row including this row's file) is HELD on Q57-1 and saved in held/td, not under runs/: do not land it with tc.

No `// Flags:` line changes (catalog CompilerFlags unchanged for both rows). Test PassPatterns unchanged (`00589c55_TEST PASS`,
`005931f5_TEST PASS`), both tests rewritten (new `// Pass:` lines name the same patterns).

Note: evidence/land_check_pre.txt is the rerun on the final files (screen OK; it stops only at the claim stage). The UNEXPECTED.txt it names was in the deleted lc/ work directory; it held only that claim line.

Follow-up: the two NOADDR stubs this object emits (~list -> retail 0x00593A08, ~map -> retail 0x00593EE9) are handed back as new rows in run te (symeq-identical copies).
