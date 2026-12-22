# booltraits
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 00403ff0 `CPersistTraits<bool>::TransferIn`: already its self, PDB, unchanged.

## Rows to edit (2)
- 00580194 CPersistTraits<CHeroMarriageInfo>::TransferIn: sr/SR9/recipes/00580194.cpp. The bool reader is bound with references instead of pointers. Self unchanged.
- 007ae3d0 CPersistContext::TransferMap<bool, CCharString>: sr/SR9/recipes/007ae3d0.cpp. Drops the row's own strong, differing copy of 00403ff0 and its local string, map and parser models.

## Settled
- Copy of 00403ff0 in both recipe objects: IDENTICAL (read).
- Screen flag "004115a0 differing copy, new" in 00580194 (22 bytes, not reached): the landed row emits that symbol already (symbol index). Landed source and recipe have the same opt-ins for it (FORCEINLINE_TEXT_EQ, TEXT_EQ_COMPARE_ZERO) and both include fable_string.h before the size pragma (read), so the copy should be unchanged HEAD debt (inferred). Confirm with kit/debt_changed.py before the gate.
- Landed 006c9490 and 008315c0 hold a differing copy of 00403ff0 (472 v 521 bytes), called by their own code. The home is pick-any and keeps its name, so this is old debt; do not touch them here.
- 007ae3d0 calls four homes by better names than their selves (rows.tsv, `callee home`): 007adaf0 and 007ab8a0 are held by A; 007ad270 (GFSerialiseMapBinaryOut with `struct less`) is open; 004046b0 is bound as `~list` where the self is `~_List_base`. HEAD's 007ae3d0 binds 004046b0 the same way, so nothing gets worse.
- Group marriage (SR1) has recipe 00580928 beside it; no shared row.

STATUS: READY
NOTE from main, 2026-12-22: 00580194 is done in B_STRONG_21; 007ae3d0 waits until 006c9490 and 008315c0 hold an equal copy of 00403ff0 (scalar_readers).
