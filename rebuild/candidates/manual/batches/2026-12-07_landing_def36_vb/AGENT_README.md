# runs/vb (DEF36 scope 1, ruling R35-1 (a)): 0x0050FA40 _Vector_base<long>(n,a) and 0x00D38F30 vector<long>(n), onto stlport/fable_containers.h

| row | old self | new self | grade |
|---|---|---|---|
| 0x0050FA40 (56 B, speed TU, `ret 8`) | ??0?$_Vector_base@PAXV?$allocator@PAX@std@@@std@@QAE@IABV?$allocator@PAX@1@@Z (row-local, void*) | ??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z | strict RELOCATION_MATCH PASS |
| 0x00D38F30 (58 B, speed TU, `ret 4`) | ??0?$vector@J@std@@QAE@I@Z (row-local one-argument template) | ??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z (FableWin.pdb, one PDB) | strict RELOCATION_MATCH PASS |

- R35-1 (a): the long instance follows by template structure from 0x00D38F30's FableWin spelling (its only caller, 0x00D38F3E); no
  descriptive line (std:: spelling, GOTCHAS beh34). The landed "(ICF)" comment is corrected in the new 0x0050FA40 source (retail keeps the
  same sequence at 0x004CD9D0, its own address). After the run `_Vector_base<void*>` names 0x00450E3A only (binder 0x00477428).
- 0x0050FA40 is a port rather than an in-place rename (R522-7: the row-local model's template argument changes): explicit instantiation of
  the shared header's `_Vector_base(size_t, const _Alloc&)` (precedent 0x005D82F3, which is /Os; this TU is not, so no pragma). Test: the
  landed standalone test with the element respelt long (comment + three type lines).
- 0x00D38F30: explicit instantiation of the shared `explicit vector(size_type n)` with the decl-only opt-in
  **FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY** (granted with R35-1): `_Vector_base(size_t n, const _Alloc& a);` under `#ifdef`, the old inline
  body as `#else`, so the TU calls 0x0050FA40 as retail does. Test: the landed test, unchanged.
- Header: HEADERS/stlport/fable_containers.h = the worktree's (cmp-equal to the repo's) + that block (fable_containers.h.diff, 7 lines).
  BRIEF_BEH42.md names neither fable_containers.h nor fable_map.h (grepped). hdrcheck2: CHANGED, default and all 255 existing macros =same;
  only the new macro DIFF (evidence/HDRCHECK2.txt). No FABLE_STATIC_ASSERT_AT in the header below the insert. Includer preprocess compare
  (evidence/PPINCLUDERS.txt): every landed row / test / header naming __LINE__ plus 300 random includers, 3,256 files: 3,254 same, 2 DIFF =
  the two R34-1 tests (their own abort() macro expands __LINE__ in this header below the block; ruled test-only at landing def34_vs);
  both re-graded under this overlay: RELOCATION_MATCH PASS.
- TABLE_CHANGES: delete ??0?$_Vector_base@J@std@@QAE@IABV?$allocator@J@1@@Z -> 0x0050FA40 (the old 0x00D38F30 model's base call; witness
  0x00D38F30, in the run). No add line: the new 0x00D38F30 object calls 0x0050FA40's new self (SELF_SYMBOLS).
- DEBT.tsv (R35-1), two lines, both not leaf-referenced and not reachable (pk_all with the new address): CThingManager_OnLevelUnload_00525d90's
  row-local `_Vector_base<long>(n,a)` copy (47 B, no `n != 0` test), and CTriangleStripifier2_BuildVertexAndPolyMaps_00f3e6b0's copy (52 B,
  the /Os `template<> inline` specialization under FABLE_RETAIL_STRIPIFIER_VERTEX_MAPS_PASS30, "scaffolding, not retail"). Both read NOADDR
  before the rename and NEQ at 0x0050FA40 after it. Census (gen/census.py at wt_DEF36 HEAD, catalog flags, 0 CLFAIL; evidence/SYMEQ_CENSUS.txt
  with its limits): 6,433 candidate rows + a 969-row delta of direct includers of the vector-naming engine headers. Result: 35 carriers of
  the long spelling, 33 identical to the run's 0x0050FA40 copy, 2 NEQ. The old void* spelling's only carrier is 0x0050FA40's HEAD object
  itself, so the rename flips no other carrier. Rows that reach those headers only transitively were not compiled.
- Gates (evidence/): no warnings (strict and non-strict); relsym 0 problems (with the run's SELF_SYMBOLS; the new base spelling is in no PDB
  set by construction); pk_all 0 NEQ on both (all NOADDR, none reachable); no ??_7; ppcheck same x3.
- relabel.tsv: 0x0050FA40's catalog name std::_Vector_base<void*,...> -> std::_Vector_base<long, std::allocator<long>> (coordinator relabel;
  the moves below are the same with and without it). 0x00D38F30's catalog name (std::vector<long>::vector) already agrees.
- EXPECTED_MOVES (measured, gen/trkrun.sh): 0x0050FA40 split_unknown -> agree_std, 0x00D38F30 split_fixable -> agree_pdb. 0x00450E3A does
  not move (split_unknown before and after).
- land_check pre stops at the claim check (coordinator); lcrest PASS (holds, results, stale, HEAD grade + pk_head).
- Outside the run (NOTES): the landed 0x004CD9D0 comment still says "folded; byte twin of the landed _Vector_base<void*> 0x0050FA40".
