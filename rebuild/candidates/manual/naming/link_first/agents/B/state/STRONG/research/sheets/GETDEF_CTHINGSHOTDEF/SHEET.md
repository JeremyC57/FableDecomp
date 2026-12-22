# GETDEF_CTHINGSHOTDEF
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 0078b230 `CDefinitionManager::GetDef<CThingShotDef>(long, CDefPointer<const CThingShotDef>*) const`: FableWin PDB (one set, the exact spelling); ten landed rows bind it. The five other GetDef(long) homes with the same body are told apart by the def type each caller uses (SR8).

## Rows to edit (5)
- 0078b230: sr/SR8/recipes/0078b230.cpp (explicit instantiation; strong -> pick-any).
- 008c0900, 008f3100: sr/SR8/recipes/<addr>.cpp.
- 007bd2d1 (claim): its copy is 101 bytes against 108. Read cause: `#pragma optimize("y", off)` and `("s", on)` stand above the headers, so GetDef's body is compiled for size, and the row lacks FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD. Move both pragmas below the last include and add that define. Landed 007bd527 is the same kind of function in that form, and its copy is IDENTICAL. Correct the Inline-budget comment. Other copies of the row change mode too: run kit/debt_changed.py; each must become equal to its home.
- 007c0e80 (claim): its copy is 110 against 108; it has local CDefPointer, CDefClassBase and CDefinitionManager models with another Reset. Port to the shared headers in the way of landed 007c0ad0 (the other CreateShot overload, copy IDENTICAL): take that row's define and include list, keep this row's function body. Watch the points in its Shape comment: the uninitialised weapon_tc local under a named HasTC bool, and FABLE_RETAIL_CTHING_GETTC_EXPANDED.

## Settled
- comdat_cmp IDENTICAL (read): 008c0900, 008f3100 against the recipe home; screen: 007bd527 007c0ad0 0087f3a0 008c64f0 008c6860 008f3310 008f3630.
- Rule 3 holds only if both 007bd2d1 and 007c0e80 become IDENTICAL in the same kit. If one does not, stop: 008c0900 and 008f3100 cannot land against a strong home.
- 008c89d0 binds 007c0e80 by an invented spelling; its self does not change, leave.

STATUS: READY TO TRY (compile 007bd2d1 and 007c0e80; their copies of 0078b230 decide)
