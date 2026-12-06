# runs/ctl (agent DEF13, 2026-12-06): CControlsDef unit -- Alloc port, R1 implicit ctor, ??_G respell (PRIORITY def14)

land_scripted run dir, 3 rows, worktree wt_DEF13 3e0ee609b4. No header change.

- **0x00432180 ?Alloc@CControlsDef@@SIPAVCDefClassBase@@XZ (owner, R522-7 PORT):** the row-local novtable chain with a declared inline `CControlsDef() { }`
  (1-instruction ??1CParentDefClassBase copy, incomplete vftable) -> the shared CParentDefClassBase.h (FABLE_RETAIL_CPARENTDEFCLASSBASE, inline base ctors,
  typed members) with CControlsDef declared in the row (no engine header; DEF12's 0x00430430 declaration moved here unchanged plus `static Alloc`). Ego_r.pdb
  and FableWin.pdb both mark CControlsDef's default ctor, copy ctor, operator= and virtual dtor compiler-generated: none is declared (R1).
- **0x00430430 ??0CControlsDef@@QAE@XZ (R1 form, def12_pdcbG ruling 4):** Option S thin row of 0x00432180 (the implicit ctor's COMDAT; no retail caller).
- **0x00430480 ??_GCControlsDef@@UAEPAXI@Z (respell):** FableWin.pdb spelling (one PDB set: proven; Ego_r names the ??_E alias), slot 0 of ??_7CControlsDef@@6B@;
  Option S thin row of 0x00432180. Was the made-up ?ScalarDeletingDestructor@CControlsDef@@QAEPAXI@Z. relabel.tsv / CATALOG.tsv fix the catalog name (one WARN
  STANDIN_LEAF in the new grade reads it).
- **Checks (evidence/):** byte compare of the owner object: Alloc 82, ??0 60, ??_G 30, ~CControlsDef 49, ??1CParentDefClassBase 33, ??_GCParentDefClassBase 52: 0 diffs.
  Grades (graded with FABLE_ROOT = a symlink sandbox holding rows/00432180.cpp, so the thin rows include the ported owner): HEAD strict 00432180 HEADER_POLICY,
  new strict RELOCATION_MATCH PASS x3; HEAD tests unchanged (self-contained) PASS; pk 0 NEQ HEAD and new; relsym 0; vtgate 4 vftables 0 unbound; ??1 / ??_G
  CParentDefClassBase = 0x00430300 / 0x004303F0's (f476d3e250ae / 954b80ceb747); ppcheck same; tracker = EXPECTED_MOVES (1); land_check pre stops only at the
  claim, lcrest PASS.
- **Census (NF532-4, evidence/CENSUS.tsv):** the 8 HEAD sources declaring CControlsDef: every landed ??_G / ??0 / ??1 CControlsDef copy (93bf6a357c61 /
  3a5d3d914ebf / cc0781526df7: HEAD 0x00432180, 0x00430430, 0x004304A0) equals this unit's. s_unit_check OK for the unit (sandbox with every run row).
- **Landing:** relabel.tsv, then the unit (land_scripted copies every run row before grading, so the thin rows compile the new owner). The witness lines naming 0x00430430 (the three CControlsDef
  slot bindings) stay valid: the thin row's object emits the same vftable.
