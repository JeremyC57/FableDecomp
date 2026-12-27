# Script tables: research plan (D1, 2026-12-27, measured at 4a1b914bfa)

Files here: `SCRIPT_TABLES.tsv` (111 lines, one per line of the list), `SCRIPT_SLOTS.tsv` (every wrong or missing slot with address, right name, PDBs, landed row), `SCRIPT_EXTRA_ROWS.tsv` (rows that are not on the list and write one of the tables wrong).
**How measured.** 6,482 landed rows were compiled from the HEAD tree (0 failed): every row from 0x00CD0000 to 0x00F3FFFF with a file of its own, and the 20 rows outside that A's sweep names for these tables. Every class table in the objects was read against Fable.exe by a reader of my own and by `vtgate2.py`. Names were looked up in all three PDB files with two tools, same result.

**Result:** 111 lines are 107 table addresses. None is right already; all 162 rows are still wrong. 102 of the 107 addresses are wrong only in rows of the list.

## Causes
| No | Cause | Lines | Cure | State |
|---|---|---|---|---|
| 1 | Local template `CEntityScriptBinding<T>` with one of two functions, in the `Main` rows | 46 | landed header `engine/CEntityScriptBinding.h` | all 46 tried: equal, tables right |
| 2 | Row of a deleting destructor with a class that has only the destructor | 20 | thin row of the constructor (once: of the destructor) | equal copy found in all 20 hosts |
| 3 | Local model of the level script in constructor / `Alloc` rows | 9 | shared script header, constructor behind a switch | all tried, right |
| 4 | Class lacks its own functions (4 entities, 2 level scripts) | 6 | nested class of the header; one new switch; one thin row | 5 tried and right, 1 equal copy found |
| 5 | Local entity base and entity with an invented `v00` in constructor rows | 12 | nested class of the header; two need a new switch | all tried, right |
| 6 | Local `CPredicate_And` | 4 | thin rows of 0x00EF6DE0; header in the `Main` rows | equal copies found; 2 of 3 `Main` rows tried |
| 7 | Local predicate classes in `Main` rows | 3 | three landed predicate headers | 15 of 16 rows tried are right |
| 8 | Local handle class | 1 | shared handle class or its slot list | 11 rows tried: slots 1 to 29 right in 9, slot 0 in 3 of them: question 1 |
| 9 | Invented helpers that destroy handles, movies and things by hand | 4 | natural form, as the landed 0x00EB2900 | 2 of 26 rows tried: 0x00EB3740 equal (slot 0 not), 0x00EF3F00 not |
| 10 | Local or invented thread classes, invented `CScriptThingRuntime` | 3 | shared thread classes, form of 0x00F09420 | 0x00D16DC0 right; two others tried without the pragma, not equal |
| 11 | Local definition classes | 3 | thin row; `CFeatDef` header; `CFireHeartPatternDef` header | 2 right, 1 in part |

**One change, many tables.** Cause 1 needs no header change at all: 46 tables. Causes 2 to 5 need nine script headers, each a switch of 3 to 12 lines: 47 lines of the list. The three tables of handle, movie and script thing are different: one fault of slot 0 (question 1) stands in 130 + 177 rows that are not on the list, and no single row can close those tables.

## Kits, in this order
| Kit | Rows | Tables it closes | Headers | Homes |
|---|---|---|---|---|
| 1 C_SCRIPTBIND_1 | 46 | 46 | none | none |
| 2 C_SCRIPTCTOR_1 | 49 | 45 addresses (47 lines) | 9, add-only | none changes selection |
| 3 C_SCRIPTSPAWN_1 (threads and definitions) | 11 | 012DF764 012F7EBC 012FB5C8 012FB778 012CCC50 and the invented thread tables | CFeatDef, CFireHeartPatternDef | 0x00F344C0, perhaps 0x00F33DC0: strong to pick-any |
| 4 C_SCRIPTPRED_1 | 19 | 012F6628 012F6780 012F678C 012E1B70, predicate tables in part | none | three template copy constructors, pick-any by the compiler's rule |
| 5 C_SCRIPTHANDLE_1 | 20 | predicate tables, rest | after question 1 | none known |
| 6 C_SCRIPTMOVIE_1 | 17 | 0126008C, 01260EF4 in the listed rows | after question 1 | none known |

A line whose rows stand in several kits closes with the last of them: 012C2FF4, 012C32F0 and 012C2FE8 with kits 4 to 6, 0127094C and 0126008C with 5 and 6.

## Questions
1. **Slot 0 of handle, movie and script thing.** Where a row only declares the destructor, because its function calls it, the object's copy of the deleting destructor calls it too (30 or 46 bytes). Fable.exe's copy has it expanded. `vtgate2.py` counts this as wrong, A's list does not. Among the measured rows it stands in 143 handle, 180 movie and 48 script-thing rows (of the list: 13, 8 and 5). One cure for all would be a kit of its own. Tried on 0x00EB3740: the visible destructor and `inline_depth` 1 or 2 change the own function. For C or A: do kits 5 and 6 wait for it, or may they land with slots 1 and up right and slot 0 as at HEAD?
2. **Unused copy with the predicate headers.** 12 of the 15 rows that match get a copy of `~CIsThingAlive` or `~CIsThingConscious` of 25 bytes that nothing in the object uses; the homes expand `~CScriptThing`. A forced inline destructor does not remove it. Is it accepted as an unused copy (owner, 2026-12-23), with the proof per row?
3. **Pragma.** The thread rows match with `#pragma inline_depth(1)`, as the landed 0x00F09420 and 0x00F081E0 do. May eight more rows use it?
4. **MAY list.** 0x00F344C0 is `??0CFeatDef@@QAE@XZ` (now an invented name), compiler-generated in Ego_r.pdb and FableWin.pdb (rule R1).
5. **Own names.** 0x00D907B0, 0x00D90B30, 0x00E02950, 0x00E96660 and 0x00EF3F00 have a `Main` of a global class; all three PDBs have the nested name with access E. They are respelled in kits 5 and 6.

## Not known
- 0x00EF3F00 and its like: which natural source gives the mix of expanded and called destructors (two tries: 651 and 715 bytes, 547 wanted).
- 0x00E386E0: the shared predicate base inside its `inline_depth(0)` region changes the function.
- 0x00F342B0: the table is right on the shared header, `resize` is still expanded away.
- 0x00E04BD0, 0x00F08E90: first try without the pragma not equal. Not tried: the other rows of causes 7 to 10.
- Used wrong destructor copies in three landed constructor rows that kit 2 only touches as hosts: 0x00DE0320, 0x00E5D140, 0x00E62830.

## Answers of C's main session (2026-12-27, 09:27 UTC)
0. C_SCRIPTBIND_1: rows claimed, may be built when copy check, tests and census are clean. Order after kit 2: 3, 4, 5, 6.
1. Slot 0: kits 5 and 6 may land with slot 0 as at HEAD, if the gate passes by itself (table BETTER, no slot worse, no accept record, no slot_copy.tsv line) and the README names every row whose slot 0 stays wrong. Such a table is "slots 1 and up right", not finished. The common cure is a research task after kit 4: first where Fable.exe calls the destructor and where it expands it, by object file of the PDBs (as for 0x0123675C, EXTRA_RULES 2026-12-26).
2. Unused copies of ~CIsThingAlive / ~CIsThingConscious: yes, with the full form of harmless_copy.py (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt, "Cures tried", every block in the emulator proof with the control, the home first in link_order.txt). Not shown for one: that row stays out.
3. `inline_depth(1)`: allowed (owner, 2026-11-08) only for expanded against called. Order: natural control flow, then the /d2inlT or /d2inlS row flag, then the pragma with the smallest N, the reason and the Revisit marker in line 2. Every one of the eight rows needs the try without it. No two-view CScriptThing.
4. 0x00F344C0: name right (FableWin.pdb, Ego_d.pdb; Ego_r.pdb has no such symbol). For A: the flags of the class records of both PDBs and what stands around it in the object. Calls at 0x00F34436 and 0x00F349BB.
5. The five nested `Main` names: agreed, all three PDBs; callers and bindings go with them.
- Small kit asked for by C (2026-12-27): 0x00D907B0 and 0x00D90B30, the nested `Main` names with private access and their wrong CScriptThing table 0x01238C8C.
