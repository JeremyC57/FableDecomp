# BEH54 held uGP: CDiskFileWin32::GetPosition 0x0099ABD0, port + respell (1 row), held by R41-1

`rows/0099abd0.cpp` is the member on engine/CDiskFileWin32.h, `?GetPosition@CDiskFileWin32@@UBEJXZ` (Ego_r 0x00B04580 + FableWin 0x02FEDFD0). It calls
SetFilePointer through `__imp__SetFilePointer@16`, as the sibling 0x0099ABF0 does. It was RELOCATION_MATCH + PASS (strict) with a new linking test
(`tests/`), pk 0 NEQ, and vtgate2 OK for every CDiskFileWin32 vftable emitter with VTG_EXTRA. Its table lines are in `TABLE_CHANGES_lines.tsv`: add the
PDB self as slot 7, and delete the made-up IAT global `_CDiskFileWin32_SetFilePointerIAT_0099abd0`. Its only reference in the image is vftable slot 7
(.rdata 0x0122D088).

Why held: engine/CDiskFileWin32.h defines GetPosition inline (`return Position;`) unless one of three per-TU macros is set. A census of the 95 landed
rows that define FABLE_RETAIL_CDISKFILEWIN32 without those macros, compiled at HEAD, found 25 objects (a lower bound: Option S thin rows that include those owners were not counted) that define that inline copy
(`evidence/census_inline_getposition_definers.txt`). Today each is NOADDR. Binding the PDB name to 0099abd0 makes each a NEQ copy at a table address
(R41-1, as applied at def41 / def45).

Unblock (RULINGS_NEEDED): either
1. make the retail branch declare GetPosition out of line by default (retail truth: slot 7 is the out-of-line 0x0099ABD0). That is a header change:
   hdrcheck2 would show DIFF for the includers that emit the vftable, though only their pick-any copy goes away; or
2. add FABLE_RETAIL_TGA_DISK_POSITION_PASS29 (or a new add-only per-TU macro) to the 25 rows, regrade them, then land uGP.
