# P5C_C3_2: five CTCAIScratchpad script flags take their Ego_d static-member names (agent C, PLAN5 round 5), 5 tracker moves

C3 records from `plan5/assign/c/C3_unknown_data.tsv`, the CGameScriptInterface Set/Get type-split group (round-5 ruling: a PDB name of
the global itself wins, type included). Ego_d names each byte as a public static member of CTCAIScratchpad
(`ghidra_out/egod_carved_names.tsv`, one PDB set), and also names the accessor pair that writes and reads it; the landed accessor rows
0x0088FA80..0x0088FBD0 pin each address. The binders had three spellings each (`unsigned char g_x` in the Set rows, `bool g_X` in the Get
rows, a game-side `bool` name); all now read `bool CTCAIScratchpad::<Name>` (type `_N`, the PDB symbol's), proven object-equal.

| datum | new spelling | binders respelt |
|---|---|---|
| 0x013BAE18 | `?PlayerUsingMeleeDummies@CTCAIScratchpad@@2_NA` | 0x0088FA80 (definer), 0x0088FA90, 0x00929F70, 0x0092A0C0, 0x0092A220 |
| 0x013BAE19 | `?PlayerUsingRangedDummies@CTCAIScratchpad@@2_NA` | 0x0088FAA0, 0x0088FAB0, 0x00929F70, 0x0092A0C0, 0x0092A220 |
| 0x013BAE1A | `?PlayerUsingWillDummies@CTCAIScratchpad@@2_NA` | 0x0088FAC0, 0x0088FAD0, 0x00929F70, 0x0092A0C0, 0x0092A220 |
| 0x013833D0 | `?PrizeTavernTable@CTCAIScratchpad@@2_NA` | 0x0088FB20, 0x0088FB30, 0x007D8AB0 |
| 0x013BAE25 | `?SpotTheAdditionBeaten@CTCAIScratchpad@@2_NA` | 0x0088FBC0 (definer), 0x0088FBD0, 0x007D8AB0 |

- **Header:** `engine/CTCAIScratchpad.h` gains the eight Ego_d statics under a new switch `FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS`
  (no other includer defines it; respell_batch `--headers`: 88 includers, the 14 that differ are this kit's rows).
- **Byte-neutral spellings:** the three stand-in Set rows that take an `unsigned char` keep the byte store as
  `*(unsigned char*)&CTCAIScratchpad::X = val` (a bool assignment would normalise); 0x007D8AB0's local empty `enum ETCInterfaceType {}`
  becomes the shared `engine/ETCInterfaceType.h` (the header's StatGetInterfaceType needs the enumerators).
- **Shared rows:** 0x0088FA80 and 0x0088FBC0 are in lane A's E3 records and 0x00929F70 / 0x0092A0C0 in A's C7 / B3 lists (their self
  names, untouched here); no pending kit or decision touches them.
- **Left (T3_ADD):** 0x013BAE1B CheapHeadLooking, 0x013BAE1C QuitTavernGame, 0x013833D8 BoastingEnabled: declared in the header, but some
  binders keep local CCharString / CTCBase / C3DVector / ETCInterfaceType models that collide with it (FINDINGS.md).

- Queue subject: `land: P5C_C3_2, five CTCAIScratchpad script flags take their Ego_d static-member names, 14 rows, 5 tracker moves`
- Body: `PLAN5 C3 type-split group by the round-5 ruling: Ego_d names each byte as a CTCAIScratchpad static (one PDB), pinned by the landed CGameScriptInterface Set/Get accessors. engine/CTCAIScratchpad.h declares the eight statics under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS; 14 binder rows respelt to bool CTCAIScratchpad::<Name> (objeq_rename), 15 old spellings deleted. 0x013BAE1B / 0x013BAE1C / 0x013833D8 left on T3 (binders with local models that collide with the header). Gated at 12f5afaa90: 5 moves = expected.`
