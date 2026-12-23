# E1_THIN_1: 38 rows are thin rows of the file that defines their variable

Built at 316196c4a2 with `respell_batch.py prep / build` (edits: `logs/edits.patch`). No function byte changes, no header changes.

**Problem.** Retail has one copy of each variable below. The landed rows define it once per row: the function that uses it in one file, its initializer, its destructor at exit or its neighbour function in another. A program linked from these objects has several separate variables, so an initializer fills one and the user reads another.

**Change.** Each of the 38 rows includes the file of the unit's main row and has no code of its own (Option S, owner ruling 2026-11-24). That file already defined the variable and already held the function with retail's bytes (list RS5, `SPLIT_VARIABLES.tsv`). The files of the main rows do not change, except one comment: 0x005EB3A0 gets its full leaf name in the `// Leaf:` line.

| unit (home) | thin rows | variables defined once now |
|---|---|---|
| 0x005E9E70 | 0x01229160 | 0x013B8C48 |
| 0x005EB180 | 0x01229150 | 0x013B8C50 |
| 0x005EB3A0 | 0x01229170 | 0x013B8C58 |
| 0x006B3E60 | 0x01229370 | 0x013BA8EC |
| 0x007E4D70 | 0x01229DD0 | 0x013BAE84 |
| 0x007E5FF0 | 0x01229DE0 | 0x013BAE8C |
| 0x007E7580 | 0x01229E10 | 0x013BAEA4 |
| 0x00932B50 | 0x012219E0 0x01221A00 0x01221A20 0x01221A40 0x01221A60 0x01221A80 0x0122A310 0x0122A320 0x0122A330 0x0122A340 0x0122A350 0x0122A360 | 0x013BB6C4 0x013BB6C8 0x013BB6CC 0x013BB6D0 0x013BB6D4 0x013BB6D8 |
| 0x009392A0 | 0x01221B60 0x01221B80 | 0x013BB6F4 0x013BB6F8 |
| 0x009F0240 | 0x0122A940 | 0x013CAA54 |
| 0x00B70230 | 0x00B7C510 | 0x01437864 0x01437874 0x01437884 |
| 0x00C969D0 | 0x00C96800 0x00C969B0 0x00C96D20 0x00C97600 0x00C98E80 0x00C99060 0x00C99400 0x00C998B0 0x00C9A230 0x00C9B9F0 0x00C9BC10 0x00C9BC30 0x00C9BC50 | 0x013A3DE0 0x013A3DF0 0x013A3DF4 0x013A3DF8 0x013A3DFC 0x013A3E00 0x013A3E04 0x013A3E08 |
| 0x0121F7A0 | 0x0121F780 | 0x013BAFD8 |
| 0x01223F60 | 0x01223F00 | 0x013C5A98 0x013C7AC8 |

**Names.** Every row keeps its function. Twelve `_$E` rows take the number that the compiler gives the function inside the whole file (0x01221A00: `_$E1` to `_$E4`); their leaf lines and self_symbols lines follow. 0x012219E0 and 0x0122A310 keep `_$E1` and `_$E2`; their self_symbols lines state it, because two rows of the unit give these numbers up.

**Left for a later kit.** Fourteen rows of the same kind. For thirteen the unit's file has a copy of a template function that differs from its home (units 0x00839940, 0x006B42F0, 0x0070D940, 0x009397E0, 0x00B4AC10, 0x00BDF100) or calls the wrong `LowerBound` (0x009582D0). That file has to be put right first. The fourteenth is 0x01223CB0: its test links the row's file and would need the functions of the whole unit 0x009866C0.

**Compiler flags.** A thin row is compiled as its unit is. Two catalog lines change for that (CATALOG_EDITS.tsv): 0x00B7C510 gets `/d2inlT128` as 0x00B70230 has, 0x00C96800 gets `/Gr` as 0x00C969D0 has. The other 36 rows had the unit's flags already.

**Vendor rows.** The thirteen libvorbis rows (smallft.c) keep their `// Vendor-proof:` lines; the unit file is the whole smallft.c.

**Checks.** built and checked at 316196c4a2. Strict leaf and headers 39 of 39; pre-check passed, 2 naming moves of 2 expected; kit tests 39 of 39 (tests unchanged); class tables 14 objects with tables, 14 GATE2 OK; call targets 119 references, 0 bad, 2 through stand-in names; pick-any copies: 0 differ from their home, 0 unbooked that stop; clashes 0; orphans 0; ship.sh dry run rc 0. Home change: 0x00B7C510 goes from strong to pick-any, because its unit's file defines it inline; its bytes are retail's. SELF_MULTI_OK.tsv has 14 lines and RESIDUAL_OK.tsv 2 lines for `_$E<n>`: a number that VC7.1 gives anew in each file. TABLE_CHANGES.tsv takes five bindings of `_$E2` away whose only user has another number now. The full gate and the link were not run.


## Landing
- Queue subject: `land: 38 initializers, exit destructors and neighbours use the one variable of their unit (E1_THIN_1)`
- Body: `Name-risk work, list RS5, variables. Each row defined its own copy of a variable that retail has once. The rows include the file that defines it now. No function byte changes.`
