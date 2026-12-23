# C7: engine spellings 0x009E0000-0x00A7FFFF (562 entries)
Counts: auto 243 (227 by a proven patch, 16 need no edit) + hand 198 + for_others 121 + open 0 = 562.
In 16 cases no call or slot binds the listed name for the row's own function (unreferenced copy or data): nothing to edit.

Files: EDITS.tsv (one line per row and name; the patch is named in `evidence`), ROWS.tsv (per-row result), GROUPS.tsv, KITS.tsv (rows that must land together, 252 kits, 238 with no open binder),
FOR_OTHERS.tsv, OPEN.tsv, blocks/rows (303 proven sources), blocks/headers.patch (24 shared headers, add-only opt-ins behind FABLE_RETAIL_*_HPORT_* macros), respell/KIT.tsv + HAND.tsv (input for respell_batch.py),
blocks/rows_header_stop (31 rows whose names are proven but whose text the landing gate would refuse; counted as hand).

Coverage curve (entries closed after each group): sort/heap families 60 rows 65; ??_G thin rows 8 rows 79; CResource destructor 6 rows 85; use-side names 55 rows 137; self names 84 rows 194;
containers 36 rows 218; CPersistTraits 7 rows 222; CBaseIntelligentPointer 52 rows 243.

How a row is proven: landed text against edited text, all sections equal apart from names (family rows, ??_G rows, 009f0e30, 00a47ef0, 00a61d20: own function only), own function equal to Fable.exe,
every asked name bound to the retail call target, no name that was right before made wrong. The last pass applied all patches to a clean copy of the worktree and compiled them there: see data/verify.tsv.
Checks: 20 of 20 random entries held against a plain disassembly of Fable.exe; a wrong name, a wrong target and changed code were each refused (tools/mistakes.py).

Byte-twin rule of today: 22 homes of the kind rechecked, all other homes scanned for twins within 0x4000. One decision changed: 009f0e30 is map<CCharString,unsigned long>::erase (twin 009f0c40 is the
_Rb_tree one), proven. The six other homes with twins (009e4710, 009ee7b0, 00a376a0, 00a37720, 00a47ef0, 00a61d20) have them only in other units: unchanged.
Also changed on the way: 00a547c0, 00a7efe0, 00a7f060 and 00a6b1a0, 00a6e5e0, 00a7d570, 00a7d610 (last four are no entries) were landed with `class pair`; the PDBs only have `struct pair`.

Pitfalls: a patch carries every name of its row, so follow KITS.tsv. The worktree is a fixed older commit: rebase the patches. Names of rows whose self changes need the test, the index and self_symbols updated.
Some patches give a local stand-in the PDB name through a template specialisation: right name, not pretty source.
Not checked: row tests (none compiled or run), respell_batch.py itself, the pick-any debt check, the current main (claims read from the worktree), the 198 hand entries beyond their exact new name.
