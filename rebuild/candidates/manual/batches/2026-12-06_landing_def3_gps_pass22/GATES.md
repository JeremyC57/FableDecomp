# runs/gps_pass22 -- gates (agent DEF3, 2026-12-06, worktree e7ac4d786b)
| gate | result |
|---|---|
| retail xref of 0x013B8A98 (gen/xref.py, objdump per site) | 98 sites: 97 in the 35 landed referencers, 1 in the unlisted 0x0041CA1C accessor body; all at offset 0; no addend references |
| object census (HEAD ns objects of all 35 referencers, runwork/census_work) | 2V 18 rows, 1V 2, g_frontEndNodeList 3, g_ComponentList 2, g_ListRegistry (3 spellings) 4, g_ActiveListHead / g_PendingList / MenuStack_013b8a98 / g_BoastList / g_QuickAccessList / g_UIList 1 each (NOTES.md) |
| vland --recheck-landed HEAD strict | 11 RELOCATION_MATCH PASS, 2 HEADER_POLICY (0x00621C80 / 0x00621720) |
| vland --recheck-landed new ns / strict | 13 / 13 RELOCATION_MATCH PASS (evidence/grades.txt) |
| relocation-symbol check (evidence/relocs_*.tsv) | every relocation BOUND, except ??4CCategory 0x006255B0 (TABLE_CHANGES add, the landed row's Leaf) and 0x0121A6AC's local _$E2 (as HEAD); 19 sites bind the 1V spelling |
| pk_all --leaf (evidence/pk_new_*) | 0 leaf-referenced NEQ; reach-n NEQ: HasTC 0x004118C0 (4 rows, as HEAD), 0x0057770A / 0x005778CA one each (as HEAD), 0x005FCE60 5 (as HEAD), 0x00621C80 / 0x00621720 5 each (byte-identical to 0x005FCE60's, DEF2) |
| .drectve v HEAD | EQUAL for 11; 0x00621C80 / 0x00621720 add the __destroy_aux<CCategory*> /alternatename line (RN-DEF2-2) |
| strong definers (evidence/definers_*) | each object its leaf only; 0x0121A6AC / 0x01228E44 list none, and objdump -t shows each defining the static as an external in section 34 (1V; HEAD 2V) |
| apply_table --dry (repo root) | TABLE_CHANGES delete 3 / add 1, misses 0; HAND_TABLE_CHANGES rewitness 1, misses 0; multi-target 22 -> 22 |
| land_check pre (claim DEF) | PASS (lc/gps_pass22/REPORT_pre.md) |
| tracker dry run (runwork/trk sandbox, base agree_pdb 33,373) | exactly EXPECTED_MOVES.tsv (2 moves), agree_pdb 33,375 (TABLE_CHANGES applied; the HAND rewitness not applied) |
| hdrcheck2 | CTCInventoryQuests.h / CCategory.h CHANGED, default=same, every pre-existing macro =same (HEADERS_TOUCHED in NOTES) |
