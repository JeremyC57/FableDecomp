# The five Option S holds (coordinator review, 2026-12-14)

Codex held five rows for Claude as four proposed Option S units (README_CLAUDE.md "Five review holds"; plan in
`owner-checks/units-nav63/`, physical checks in `owner-checks/crossunit63/`). Pass 33's gate 5 asks for a standalone object with no extra
strong definition. The repo already has a route for "one retail .obj slice = one translation unit": the Option S unit (GOTCHAS 2026-11-24,
advisor ruling on pilot nf376; nf379, owner delegated). Its conditions: the owner .cpp holds every body in retail address order; each
absorbed address is a thin row (own `// Leaf:`, test and catalog entry) that only includes the owner; and condition (2), two sources that the
members share one retail .obj (one PDB without an out-of-line copy may be replaced by retail-neighbour membership in that PDB).

Membership check (coordinator, by decorated name in `ghidra_out/fablewin_obj_functions.tsv` and `egor_obj_functions.tsv`):

| Unit | Rows held | Members | FableWin.pdb object | Ego_r.pdb object | Condition (2) |
|---|---|---:|---|---|---|
| headunit63 | 0x00752B00 CTCLook::SetHeadLooking | 2 (+0x00751FC0) | tc_look.obj (both) | tc_look.obj (both) | met |
| deedunit63 | 0x007BB1F0 CTCTrespasser::FrameUpdate | 2 (+0x007BADD0) | tc_trespasser.obj (both) | tc_trespasser.obj (both) | met |
| allocatorunit63 | 0x00A64EF0 CMemoryAllocatorVariableSize::RemoveFromTree | 6 (0x00A64680..0x00A64EF0) | lib_memory_allocator_variable_size.obj (all 6) | same (all 6) | met |
| eventunit63 | 0x00C20720 CSoundEvent::CheckState, 0x00C213C0 UpdateTrackedParameters | 26 (21 landed, 5 new) | none of the 26 spellings | none | **not shown** |

What the lookup shows and does not show: for the three "met" units, the decorated names Codex gives exist in one object of each PDB; it does
not by itself prove those names belong to these addresses (that is gate 6 / 7 at landing), and no unit has yet been staged through
s_unit_check or `recheck.py --with-includers` on the coordinator's tree. For eventunit63, absence under Codex's spellings does not show
the functions lack PDB records; Codex's own note (`owner-checks/eventunit63/README.md`) says the names are descriptive ("the layout evidence
does not establish historical private libpk names", DESCRIPTIVE.tsv) and the unit's membership rests on its link experiments, not on object
records.

Notes:
- The member spellings in the three met units are Codex's (e.g. 0x00751FC0 `?IsWithinYZHeadRange@CTCLook@@AAE_NM@Z`, landed today as a
  different spelling); both PDBs carry Codex's spelling, so these are respells of landed rows that go in place with their callers.
- eventunit63 renames 21 landed CSoundEvent rows and relabels four modules (0x00C21A20 from CThemeDisplay_00c21a20, 0x00C207A0 / 0x00C20F20 /
  0x00C20F40 from CUnprovenStateObject_00C20720) and needs a private header overlay (`AFTER_MERGE.json`) plus 34 coordinated CheckState provider
  replacements. Without a membership source beyond Codex's links (the class is under `libpk/`; if it is GameCODA 2.10 SDK code, that
  library's object layout would be a candidate) it stays held.

Recommendation (provisional, pending those checks): land headunit63, deedunit63 and allocatorunit63 as Option S units (owner + thin rows, `recheck.py --with-includers`,
s_unit_check, one object per TU in link / census sets) once their rows pass the remaining gates; hold eventunit63 until its membership
is proved. This is put to the owner; nothing is applied.
