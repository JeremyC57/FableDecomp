# C_ATEXIT_2: 10 rows, five static strings lose their second definition

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02. The last five of the exit functions of C_ATEXIT_1 (landed first) and their five initializers. Every row's own function keeps its bytes. No shared header and no game function changes. The one-line edits of two of the game functions landed before, in C_LHNET_2.

## What changes

**Problem.** For a static string the compiler makes two functions: one constructs it at start, one destroys it at exit. For the five variables below two landed rows held a definition: the initializer row, and the game function that uses the variable. A program can have only one. The exit function stood as a third row, with a made-up object `g_AutoTinyThunkObject_...` and a made-up method `Invoke`.

**Fix.** The game function's file is the unit. Initializer and exit function become Option S thin rows of it: comments and one include. The object of the game function holds both functions already, with the right literal, variable and address. The three units are only read. The number in the compiler's name `_$E...` counts the functions of the file.

| Variable | Address | Initializer, name | Exit function, name | Unit |
|---|---|---|---|---|
| TITLE_NAME ("ITEMS TITLE") | 0x013B8B4C | 0x0121A8C1 `_$E1` | 0x01228EEC `_$E2` | 0x00590F0B |
| WEAPONS_SUBTITLE | 0x013B8B70 | 0x0121A9A9 `_$E1` | 0x01228F4D `_$E2` | 0x005AC10E |
| CLOTHES_SUBTITLE | 0x013B8B74 | 0x0121A9C6 `_$E4` | 0x01228F57 `_$E5` | 0x005AC10E |
| ITEMS_SUBTITLE | 0x013B8B78 | 0x0121A9E3 `_$E7` | 0x01228F61 `_$E8` | 0x005AC10E |
| UNKNOWN_THREAT_OPINION_SOURCE | 0x013BA898 | 0x0121DFE0 `_$E1` | 0x01229250 `_$E2` | 0x00682810 |

The unit rows come from the research of RS5 (name_risk/research/RS5, SPLIT_VARIABLES.tsv and thin/); the texts keep the name evidence of the present rows, and every function was compared again. How the variables were checked for further definitions stands in the README of C_ATEXIT_1.

**Still split.** 0x013B8B4C (TITLE_NAME) keeps a second definition: 0x0058F016 uses the variable too and defines it in its own file. One of the two functions has to become part of a larger unit first.

**Open work: four double definitions.** The units 0x00590F0B and 0x005AC10E also hold copies of functions whose homes are strong definitions, so a program cannot link both. They stand at HEAD and this kit neither adds nor changes one:

| Unit | Function | Home |
|---|---|---|
| 0x00590F0B | `CTCInventory::ConstructItemCategoryListPC` (the copy also differs from the home) | 0x005907AB |
| 0x00590F0B, 0x005AC10E | `CCountedPointer<NUISystem::CComponent>::DeleteData` | 0x00428B10 |
| 0x005AC10E | `CTCInventoryTrade::InitialiseBuyableItems` | 0x005A30A1 |
| 0x005AC10E | `CDefClassBase::GetSubDef<CHeroTitleDef>` | 0x005B1E5A |

The two units got their one-line edit in C_LHNET_2 and not here for this reason: gate step 6b takes such copies in a thin row as HEAD's debt only when the unit is not a row of the same kit. Who cures them: 0x005B1E5A is still strong; account A's kit E2_GETSUBDEF_2 cures it when it lands. The three others come in the kit C_TWICE_1 of account C: 0x005907AB and 0x005A30A1 join the units' files (the PDBs have them in the same objects), and 0x00428B10 becomes an instance of the shared template.

## Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 10 are equal, and in each function every address (literal, variable, constructor or destructor, exit function, `_atexit`) is the one in Fable.exe (logs/own_functions.txt). Gate step 4c (call targets) leaves rows that only include another file out.

**Copies of std::list<long> (unit 0x00682810, rows 0x0121DFE0 and 0x01229250).** Four copies differ from their homes. The unit has the same ones at HEAD.

| Copy | Home | Bytes, copy and home | Used in the object | Form in Fable.exe |
|---|---|---|---|---|
| erase | 0x00429B02 | 34, 32 | no | the bytes stand at 50 places (0x004C26D0, 0x004CB8F0, ...), all calling free 0x00BFEA14; none is named as list<long> |
| _M_create_node | 0x00429FE3 | 28, 26 | no | 51 places (0x0048C650, 0x004AA440, ...), malloc 0x00BFEA0E; none is named as list<long> |
| insert | 0x0042AB33 | 53, 37 | **yes**, by the unit's own function at +0xC08, where retail calls 0x0042AB33 | 51 places (0x0048C9A0, 0x004ABB10, ...), malloc 0x00BFEA0E; none is named as list<long>: not found as this function |
| push_back | 0x0042B687 | 45, 26 | no | 49 places (0x004AC480, 0x004AC4B0, ...), malloc 0x00BFEA0E; none is named as list<long> |

The homes are code for size, from another file of the game; this unit is code for speed. The three unused copies stay (owner's decision "Allow unused copies"). insert stays because every cure costs the unit's own match (owner's decision of 2026-12-23 21:41, as the coordinator reads it). Bytes of the unit's own function, retail 3442:

| Tried | Own function | insert |
|---|---|---|
| FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE | 3411 | 53 |
| FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26 | 3474 | 53 |
| FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE | 3317 | 38 |
| `extern template` for insert | 3470 | gone |
| `extern template` for push_back | 3474 | 53 |
| both | 3474 | gone |
| insert and _M_create_node of list<long> as specialisations for size | 3321 | 37, equal to the home |
| no edit, with /d2inlS (27 values from 10 to 90) or /d2inlT (40 values from 10 to 200) | never equal | 37 or 51 |
| `#pragma optimize("s", on)` at the end of the file, which sets the mode of every template function | 3337: the short insert is expanded there, retail calls it | 37, equal to the home |
| the same pragma with each list switch of fable_containers.h that compiles, or with `extern template` for insert (14 forms) | 3317 to 3486 | 37, or no copy |

Proof that all four do the same: DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt have a line per row and function, output in logs/control/emu.txt. They ran on valid lists of 0 to 4 nodes (logs/control/listemu.py: account B's emu_valid.py with other memory), and in some runs malloc fails. Every block of home and copy ran, and every planted mistake was found, on the final objects. One block needed a result of malloc that does not occur: the test of the value's address (node + 8) against 0 jumps only when malloc gives 0xFFFFFFF8. Each home stands before the unit in link_order.txt.

- Cures tried for 0x0121DFE0 0x00429B02: the switch FABLE_RETAIL_STLP_LIST_ERASE_DECL (the unit's own function no longer has 3442 bytes); the copy is unused.
- Cures tried for 0x0121DFE0 0x00429FE3: the switch FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE (own function 3317 bytes for 3442), the specialisation for size (3321); the copy is unused.
- Cures tried for 0x0121DFE0 0x0042AB33: see the table above: the own function has 3317 to 3486 bytes for 3442.
- Cures tried for 0x0121DFE0 0x0042B687: the switch FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26 and `extern template` (own function 3474 bytes for 3442); the copy is unused.
- Cures tried for 0x01229250 0x00429B02: the switch FABLE_RETAIL_STLP_LIST_ERASE_DECL (the unit's own function no longer has 3442 bytes); the copy is unused.
- Cures tried for 0x01229250 0x00429FE3: the switch FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE (own function 3317 bytes for 3442), the specialisation for size (3321); the copy is unused.
- Cures tried for 0x01229250 0x0042AB33: see the table above: the own function has 3317 to 3486 bytes for 3442.
- Cures tried for 0x01229250 0x0042B687: the switch FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26 and `extern template` (own function 3474 bytes for 3442); the copy is unused.

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (five callers).

**Counts.** The last five of the 35 rows of entries 195 and 238 of plan C3; both entries are closed with this kit. The five initializers are in no plan entry.

**Tests.** The five new tests of the exit functions are models: a static object of this shape is destroyed once, by its destructor. They do not run the row's code. The tests of the initializer rows are not changed. All 10 pass.

**Copies outside the kit (step 6b).** None that differs from its home.

**Selection change (gate step 7d).** The five exit functions 0x01228EEC, 0x01228F4D, 0x01228F57, 0x01228F61 and 0x01229250 were functions with external names and are static now, as every function `_$E<n>` of the compiler is.

**LEFT.tsv and RESIDUAL_OK.tsv.** LEFT.tsv has two lines: the old own name `_$E1` of 0x0121A9C6 and 0x0121A9E3 (now `_$E4` and `_$E7`) stands as text in other initializer rows too, so the builder deleted nothing for it. Each hit is the `_$E1` of that file, another static function. Nothing is left behind: the two own-name lines of self_symbols.tsv are replaced. RESIDUAL_OK.tsv answers the same text search in the gate.

**EXPECTED_MOVES.tsv** is filled from the tracker of the pre-check.

**Checks.** Behaviour tests on the staged kit: 10 PASS (logs/kit_tests.log). Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 10 rows, five static strings lose their second definition
- Body: five static CCharString variables were defined by their initializer row and again by the game function that uses them. Initializer and exit function include the game function's file now and have no code of their own. The function of every row keeps its bytes. No shared header and no game function changes. Lands after C_LHNET_2, which edits two of the three files that these rows include.
