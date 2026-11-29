# Coordinator checks of the chain rule (R502-5), 2026-11-29, on top of the initializer anchor
- **The list lands with 2 lines only** (0x0121A2DC -> thunk 0x01228AF1, 0x01224070 -> thunk 0x0122A6C0): the two rows re-derived here.
  NF502's other 49 thunk_only lines (`anchor/einit_thunks.tsv`) are not landed: each line is added only after its own re-derivation,
  so no line can close later, when its thunk closes, without its evidence having been checked.
- **Re-derivation of each row:**
  - vland `--recheck-landed`: RELOCATION_MATCH PASS.
  - The compiled `_$E1` is only `push offset _$E2 ; call _atexit ; pop ecx ; ret`.
  - vland's retail relocation names the listed thunk: CStartupDefinitionManager `dynamic atexit destructor for 'PClass'` and
    CXMVPlayer `dynamic atexit destructor for 'PlayerFont'`.
  - Both thunks are agree_std through their datum witness lines: `?PClass@CStartupDefinitionManager@@1V?$CCountedPointer@...` and
    `?PlayerFont@CXMVPlayer@@0V?$CCountedPointer@VCFontBank@@@@A`, both agree_pdb.
  - The row hashes match HEAD.
- **Tracker, list v no-list** (both with the anchor landed): exactly 2 changes, stand-in -> agree_std, at the 2 rows.
- **Planted control:** 0x0121A2DC's line pointed at the stand-in thunk 0x012288D0. Only 0x01224070 moves; 0x0121A2DC stays open.
- 0x01224070's catalog leaf is the stand-in `g_CStatic_0122a6c0_0122a6c0`. The grade falls back to the largest function, `_$E1`, which
  is the tracker's self. A catalog respell of that leaf is owed (NF503 item 1 covers the stand-in thunk family).
