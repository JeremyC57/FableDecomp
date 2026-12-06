# runs/gps_pass22 (agent DEF3, 2026-12-06): 13 landed rows onto NUISystem::CList::GPreviousSelected's PDB form (PRIORITY def7, RN-DEF2-1)

land_scripted run dir, 13 rows, 13 units (one per row), worktree e7ac4d786b. Every row's reference to 0x013B8A98 moves from the non-PDB public
`?GPreviousSelected@CList@NUISystem@@2V?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@A` (or, for 0x00621C80 / 0x00621720,
the made-up `?g_frontEndNodeList@@3UCNodeList@@A`) to the protected `...@@1V...` (protected; one PDB name set, Ego_d egod_carved_names.tsv -- egor_pdb_names.tsv / fablewin_pdb_names.tsv lack it; the nf156 queue line also cites an Ego_r S_PUB32 dump not on disk now; FableWin has the accessor; table line witness 0x0054AC90), through
engine/NUISystem_CList.h `FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT` (in the repo; RN-DEF2-1): CList members read the static directly, every other
row through FableWin.pdb's public fastcall accessor `GetPreviousSelected()` (inline; the landed 0x0054AC90 / 0x00559A90 form).

- **Retail check (all 35 referencers of 0x013B8A98, gen/xref.py + objdump):** 97 operand sites in 35 landed rows plus one unlisted body,
  0x0041CA1C `mov eax,13B8A98h ; ret` (no manifest row, no direct caller: the out-of-line GetPreviousSelected candidate, not bound). Every site
  addresses 0x013B8A98 at offset 0; no code addresses 0x013B8A99..0x013B8A9F (0x013B8AA0 is a different global, the double the table binds as
  g_MenuTimer / g_LastInputTime / LastMenuTime_013b8aa0). So every stand-in spelling bound there is another reading of the same list.
- **Rows:** 0x0048573D ClearPreviousSelected (member), 0x0121A6AC / 0x01228E44 (the dynamic initializer / atexit dtor: both define the static, now
  1V), and the outside users 0x0057770A, 0x005778CA, 0x00587847, 0x00589D30, 0x0059C8AE, 0x0059E2C7, 0x0059F304, 0x005FCE60: the define plus
  `CList::GetPreviousSelected()` in place of `CList::GPreviousSelected`. 0x00621C80 / 0x00621720: DEF2's runs/previousselected port (README there;
  CTCInventoryQuests.h _CLOSEINVENTORY and CCategory.h _ASSIGN_DECL opt-ins, carried here in headers/) with the PASS22 accessor; selves to the PDB
  virtual UAE spellings.
- **pk hygiene (RN-DEF2-3 / RN-W2B-1):** HEAD's objects of 0x00587847, 0x00589D30, 0x0059E2C7, 0x0059F304 carry a leaf-referenced NEQ copy of
  CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (64 v 60 bytes: the /Os instance). Fixed with
  `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` and `#include "engine/CVectorMap.h"` placed after the defines and before the size
  pragmas (the landed same-TU 0x005ACEDA form): EQ. 0x00589D30 also had a leaf-referenced NEQ copy of CEnginePrimitiveHandle::Clear 0x0041BE70:
  `FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY`. After the run no row has a leaf-referenced NEQ copy (evidence/pk_new_*).
- **Held out of this run (not in rows.txt; prepared rows in ../../held/gps_pass22_pk/):** 0x0053A0A1, 0x0053B321, 0x00549440 grade RELOCATION_MATCH
  strict with the same edit, but HEAD's and the new objects carry the same leaf-referenced NEQ STLport copies (map::operator[] 0x0042D5B1;
  CCountedPointer copy ctor 0x00428928, vector<CComponent*>::erase 0x00485468, vector<bool>::erase 0x0053C7EF, list::pop_front 0x0053C7D9,
  vector<map>::erase 0x0053CD05; list::size 0x0042B707 / pop_front 0x0053C7D9). No declaration-only opt-in exists for these in the STLport headers
  (not my set). RULINGS_NEEDED RN-DEF3-1.
- **Table:** 2V stays (still emitted by 0x0041E6D3, 0x00555CF0, 0x005E41E0 = its witness, 0x00625A20, and the three held rows). 1V exists
  (witness 0x0054AC90). TABLE_CHANGES = DEF2's four previousselected lines (re-checked on e7ac4d786b: the three stand-ins are emitted by
  0x00621C80 / 0x00621720 only, HEAD object census; ??4CCategory 0x006255B0 has no line). HAND_TABLE_CHANGES rewitnesses g_frontEndNodeList to
  0x0047E07F. apply_table --dry on the repo root: misses 0, multi-target 22 -> 22.
- **Grades (strict headers + strict leaf, vland --recheck-landed):** HEAD: 11 RELOCATION_MATCH PASS + 2 HEADER_POLICY (0x00621C80 / 0x00621720);
  new: 13 RELOCATION_MATCH PASS. WARNs: 0x0121A6AC RELOC_CONFLICT / RELOC_NAME on its local `_$E2` (as HEAD), 0x00621C80 / 0x00621720 RELOC_NAME
  __destroy_aux<CCategory*> -> 0x005C2A8E (as DEF2; the landed self there is made up, NAME_FIXES PRIORITY def7).
- **.drectve:** equal to HEAD except 0x00621C80 / 0x00621720, which add the `/alternatename:` line for the declaration-only __destroy_aux<CCategory*>
  (RN-DEF2-2, accepted). **Strong definers:** each object its leaf only (evidence/definers_*: comdatsel sel=1 / non-COMDAT). 0x0121A6AC / 0x01228E44: their definers files are
  empty; objdump -t shows each object defining the static as an external in section 34 (`(sec 34)(scl 2) ?GPreviousSelected@CList@NUISystem@@1V...`;
  HEAD: the same line with 2V), i.e. the storage moves from 2V to 1V.
- **Tracker (sandbox, base agree_pdb 33,373):** exactly EXPECTED_MOVES.tsv (2 x agree_unverified -> agree_pdb), measured with TABLE_CHANGES applied and
  the HAND_TABLE_CHANGES rewitness not applied (it changes only the witness column of one line). Tests unchanged (self-contained).
