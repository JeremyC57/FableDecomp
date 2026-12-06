# runs/gps_hp (agent DEF4, 2026-12-06): two HEADER_POLICY 2V emitters onto GPreviousSelected's PDB form (PRIORITY def7, RN-DEF3-3)

land_scripted run dir, 2 rows, 2 units, worktree dc8e58e686. Spelling-only: each row's references to 0x013B8A98 move from the non-PDB public
`?GPreviousSelected@CList@NUISystem@@2V?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@A` to the protected `...@@1V...`
(Ego_d egod_carved_names.tsv, one PDB name set; FableWin.pdb has the public fastcall accessor GetPreviousSelected; table line witness 0x0054AC90;
RN-DEF2-1). Self, body and bytes unchanged. Prepared by DEF3 (held/gps_pass22_hp), regraded on dc8e58e686.

- **Rows:** 0x005E41E0 ~CTCQuestCompletionUI and 0x00625A20 ~CTCQuickAccessMenu. Each row's row-local `class CList` (NUISystem) now declares
  `protected: static std::list<CList*> GPreviousSelected;` and `public: static std::list<CList*>& __fastcall GetPreviousSelected()` (inline), and
  the destructor's `GPreviousSelected.clear()` goes through the accessor. The row-local models stay (a whole-row port is item 1c, not this run).
- **Grades (vland --recheck-landed, evidence/grades.txt):** HEAD ns RELOCATION_MATCH PASS, strict HEADER_POLICY (both rows); new: the same
  (RN-DEF3-3: "not worse"). WARN lines equal in number and text before and after (38 / 38, SHARED_HEADER_AVAILABLE).
- **Relocations at 0x013B8A98 (evidence/gps_relocs_head.txt / gps_relocs_new.txt from gen/gpsreloc.py, and gps_relocs_count.txt from objdump -r):** HEAD 3 x 2V per object; new 4 x 1V per object, 0 x 2V (the
  extra one is the accessor's pick-any copy, below).
- **pk_all --leaf, HEAD v new (evidence/pk_head_* / pk_new_*):** both rows NEQ 3 / leaf-referenced 0, before and after, the same symbols and sizes
  (0 gained, 0 lost). One gained copy that reads NOADDR: the 6-byte inline accessor `?GetPreviousSelected@CList@NUISystem@@SIAAV...@XZ`
  (`mov eax,offset GPreviousSelected ; ret`), at no table address (a note under land_check's pk stage; the landed gps_pass22 rows carry the same
  accessor). Retail has the out-of-line body at 0x0041CA1C (no manifest row, DEF3's xref), not bound.
- **Table:** no line added or deleted. HAND_TABLE_CHANGES rewitnesses the 2V line (witness 0x005E41E0, which this run moves to 1V) to 0x0053A0A1,
  whose HEAD object still emits 2V (DEF3 census; RN-DEF3-1 holds it). 2V keeps emitters 0x0053A0A1 / 0x0053B321 / 0x00549440 (held) and
  0x0041E6D3 / 0x00555CF0 (runs/gps_hp_lr, ruling RN-DEF4-1).
- **.drectve v HEAD:** EQUAL (both). **Strong definers:** each object its leaf only (evidence/definers_*).
- **Tracker (sandbox, base agree_pdb 33,378):** 0 moves (EXPECTED_MOVES.tsv). Tests: HEAD's tests unchanged (no tests/ dir).
