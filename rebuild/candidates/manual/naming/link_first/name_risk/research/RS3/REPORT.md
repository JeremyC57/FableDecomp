# RS3: class tables of the long tail (2026-12-23)

Input: 1,148 class tables + 2,971 slots with a wrong name = 4,119 entries.

| | tables | slots | sum |
|---|---|---|---|
| automatic (EDITS.tsv, diffs/) | 378 | 860 | 1,238 |
| by hand (one line each in EDITS.tsv) | 263 | 614 | 877 |
| open (OPEN.tsv) | 234 | 529 | 763 |
| account B (early/, for_b/, FOR_B.tsv) | 19 | 387 | 406 |
| account C (for_c/) | 254 | 581 | 835 |

**Automatic.** 848 row texts (method `auto_text`: full text, applied by diff; my own method, not one of the brief's), 376 thin rows (`auto_thin`), 7 plain renames, 4 headers (2 of them in B's early group).
All row texts and names were compiled: own function equal, call targets retail's by name, tables right slot by slot. First 50 edits 18 %, 100: 32 %, 200: 48 %, 300: 64 %, 400: 75 %, 600: 91 %.
All diffs apply to FullDecomp 4e8b8375c9. The compiles used snapshot ef54e71a97; five shared headers got additions since (3 of my rows include one).
16 proven rows in 0x00C0xxxx / 0x00C3xxxx went to `hand`, because NE3's kit changed them meanwhile. C: 275 of 473 rows proven, 187 hand, 11 in B's plans.

**Row names.** 1,334 names in EDITS.tsv: 383 automatic, 951 by hand (class or function must be declared differently). An earlier state of these files called 1,313 of them automatic; that was wrong.

**Generator** (tools/gen.py, tools/USAGE.txt). Repeats the right tables: 6,342 copies, 158,271 slots; 379 slots in 166 copies disagree (mostly GetDebugName of CVertexShader / CPixelShader, whose headers
declare one the PDBs do not have). Of the 1,201 table addresses behind my 1,148 names it can write 846 alone. Deliberate mistakes: generator 851 of 851; prove.py 9 of 9 that alter a table (2 more swapped two overrides,
which alters none). Names at a wrong address: 369 of 416 refused; the other 47 are twins in retail, there only the table slot decides the name. 60 random edits read in Fable.exe: 60 held.

**Settled.** Stand-in names: last column of OPEN.tsv (real class, or name stays), read from the row name in slot 0; a pointer, not a proof. Pointer classes: 336 of 339 uses decided by the row's own table address
(rest: POINTERS_NO_PROOF.tsv). `__purecall`: the PDB's "pure" flag.

**Pitfalls**
1. Apply 1_HEADER before the F_ groups; without it the compiler hangs instead of stopping. Apply N_NAMES last (43 candidates include a row edited here).
2. `*_copy.diff` = 264 proven rows whose object also emits a destructor copy that is not retail's. That the retail row must come first in the link order is an assumption, not tested (also in the README sent to B).
3. "with respell": the lines in the hand tables have to follow. A renamed row's behaviour test and callers too (137 other rows use 13 of the old names).
4. VC7.1 lays overloads out in reverse order of declaration.
5. 64 objects name the empty text 0x0129AAF4 ?NullChar@CCharString@@1DB; no binding for it exists (other rows call it differently): one binding line is needed. prove.py accepts this name by a fixed exception.

**Not done.** verify_and_land.py, behaviour tests, link gate (also not for the thin rows, whose object defines the included row again). Hand lines are not tried out. No split of one / both PDBs per name.
TABLES.tsv was overwritten by a wrong call of tools/gen.py at 12:44 and rebuilt with work/rebuild_tables.py (the rule repeats RS1's 683 and RS2's 1,020 lines exactly; the 196 lines that account C's list also has are equal).
