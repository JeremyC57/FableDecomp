# BEH66 run uMG (land_scripted, PRIORITY beh66): 0x00900DC2 MinionLeaveRegion ??_G as a thin Alloc-owned row (after nMR, landed)
| row | old self | new self | sets |
|---|---|---|---|
| 0x00900DC2 | ?CAIStateGroup_MinionLeaveRegion_ScalarDeletingDestructor@@YIPAXPAXHI@Z (made-up free __fastcall stand-in, slot 0 of 0x0128A380) | ??_GCAIStateGroup_MinionLeaveRegion@@UAEPAXI@Z | FableWin 0x02B18A25 (one PDB; Ego_d carves ??_E) |
- PDB sets checked (the BEH65 line asked): FableWin has the ??_G spelling itself (ai_brain_tables.obj 830, beside Alloc 827 / ctor 829 / ??1 831); Ego_r has none.
- The row becomes `#include` of the landed Alloc row 0x00900D9E (nMR; it inlines the implicit ctor and so emits the vtable and ??_G), no code of its own. /Os comes from the Alloc
  row's own pragma (retail's `pop ecx`). Option S: one FableWin compiland (ai_brain_tables.obj).
## Gates
- vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN with the relabel applied (logs/vland_s1.log). HEAD: SHARED_HEADER_AVAILABLE CAIStateGroupBase.
- pk_all (main HEAD bindings / post): EQ 3 / NEQ 0 both (??1CAIStateGroupBase 0x008FD288, the implicit ctor COMDAT 0x008FE202, the Alloc 0x00900D9E).
- Link census (logs/LINK_census.txt: the 6 landed sources naming the class): HEAD 1 LNK2005 (nMR's implicit ctor copy v the strong ctor row 0x008FE202, R58-1); post 3: that one, and
  the thin row's included Alloc / implicit ctor (Option S thin-row form).
- Tracker: exactly 1 move, 0x00900DC2 rtti_identified -> agree_pdb. Witness 1 / 1 RELOCATION_MATCH, 0 miss. land_check pre (no-claim): PASS.
- vtgate2: GATE2 OK (logs/vtgate2.txt). Gained COMDATs v HEAD's object (evidence/SYMEQ_pickany.txt): 4, each symeq-identical to landed 0x00900D9E's object.
- s_unit_check (logs/s_unit_check.txt): OK owner 00900d9e member 00900dc2 (DEF ok).
## Table lines
- None (no binding names either spelling). relabel.tsv: `scalar deleting destructor'. No header, no descriptive line. Test: HEAD's.
