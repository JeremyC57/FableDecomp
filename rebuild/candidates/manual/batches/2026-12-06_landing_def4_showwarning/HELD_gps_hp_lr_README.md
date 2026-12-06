# runs/gps_hp_lr (agent DEF4, 2026-12-06): the other two HEADER_POLICY 2V emitters (PRIORITY def7, RN-DEF3-3) -- lands only on RN-DEF4-1 = yes

land_scripted run dir, 2 rows, 2 units, worktree dc8e58e686, BEST AFTER runs/gps_hp (that run carries the 2V line's rewitness). Spelling-only,
as runs/gps_hp: every reference to 0x013B8A98 moves from the non-PDB public `...GPreviousSelected@CList@NUISystem@@2V...` to the protected
`...@@1V...` (Ego_d; RN-DEF2-1). Self, body and bytes unchanged. Prepared by DEF3 (held/gps_pass22_hp), regraded on dc8e58e686.

**Why split off (RULINGS_NEEDED RN-DEF4-1):** RN-DEF3-3 lets a spelling-only change land on a row that grades HEADER_POLICY before and after,
but both rows' objects carry leaf-referenced NEQ pick-any copies, byte-for-byte as HEAD's (pk HEAD v new: identical symbol / size sets, 0 gained,
0 lost): 0x0041E6D3 22 of 32 NEQ (list / map / vector STLport instances, CVectorMap::LowerBound 0x0040F020, CCountedPointer<CTexture>::ReleaseData,
GFStringsAreEqual, CPixelFormat ctor, ...), 0x00555CF0 2 of 3 (list<CList*>::size 0x0042B707 24 v 16, pop_front 0x0053C7D9). RN-DEF3-1 / RN-W2B-1
hold a respell with a leaf-referenced NEQ copy even when HEAD has it; the RN-DEF3-3 question did not mention pk. Which wins here?

- **Rows:** 0x0041E6D3 NUISystem::CManager::Action (3,186 lines, 9 body uses) and 0x00555CF0 "CScrollableList::vfunc_1" (the PDB-named leaf
  ?ProcessEvent@CScrollableList@NUISystem@@UAEXH@Z; 4 uses): `#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT` (engine/NUISystem_CList.h, landed)
  and `CList::GetPreviousSelected()` in place of `CList::GPreviousSelected`.
- **Grades (evidence/grades.txt):** HEAD ns RELOCATION_MATCH PASS / strict HEADER_POLICY; new the same. WARN lines 105 / 105, same text.
- **Relocations at 0x013B8A98 (evidence/gps_relocs_count.txt):** 0x0041E6D3 HEAD 10 x 2V -> new 11 x 1V; 0x00555CF0 4 x 2V -> 5 x 1V (the extra one
  each is the 6-byte NOADDR accessor copy, as in runs/gps_hp and the 10 landed gps_pass22 objects). 0 x 2V after.
- **.drectve v HEAD:** EQUAL. **Strong definers:** 0x00555CF0 its leaf only; 0x0041E6D3 its leaf plus the non-COMDAT bodies it already defined at
  HEAD (multi-function row; evidence/definers_0041e6d3.txt, unchanged list).
- **Table:** none. After this run (with gps_hp) the 2V line's only emitters are the three RN-DEF3-1 rows (0x0053A0A1 / 0x0053B321 / 0x00549440).
- **Tracker (sandbox, base agree_pdb 33,378, HEAD + gps_hp + this run):** 0 moves.
- clang pre-check: 0x0041E6D3 fails on fable_string.h:495 (CWideStringData operator) exactly as HEAD's source does; cl compiles both.
