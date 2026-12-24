# C_ATEXIT_1: 60 rows, the exit destructors of 55 static strings come from the unit that defines the string, and five initializers too

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02, second part (30 rows), and 25 more rows of the same shape that main added because they are the last callers with a stand-in name of the CCharString destructor. Five initializer rows join them (second section). Every row's own function keeps its bytes.

## 1. The 55 exit functions

**Problem.** For a static string, the compiler makes two functions: one constructs it at start, one destroys it at exit. The 55 exit functions (0x01228AE7 to 0x0122AA60) stood as separate rows, with a made-up object `g_AutoTinyThunkObject_...` and a made-up method `Invoke`.

**Fix.** Each row is now an Option S thin row: comments and one include of the row that defines the static (ruling R1 of PLAN4, precedent 0x0121A2DC / 0x01228AF1). The compiler makes the function there, as `_$E2` in most files. For 49 rows the included file is the initializer row, which the kit does not change; for six it is a game function (second section). In a link by units each pair is one object; in a link by rows both objects define the static, the known LNK2005 of this form.

**Evidence.** 53 of the 55 statics have an exit procedure in Ego_r.pdb and FableWin.pdb that names them; each row's comment quotes it. The statics of 0x012299B0 and 0x0122A1C0 have none; they keep the landed names g_CCharString_013bad28 and g_CCharString_013bafcc ("%%%NULL"). 50 destroy a CCharString (0x0099EAE0), five a CWideString (0x0099B510). NBankFileManager::SymbolHeaderDir (0x013CA7D4) gets its first line in the binding table through 0x0122A690.

**Two statics with one name.** 0x0122A870 destroys 0x013CAA30 and 0x0122AA60 destroys 0x013D27E4. Both are called `GNullName` in the source and in the PDBs; `_GNullName` is how the object file spells it. Each is a `static` of its own file, defined in the objects of the initializer rows 0x01224170 and 0x012242D0, and the name is not visible outside the object. The two initializers stand under that name in the binding table already.

## 2. Five variables that were defined twice

**Problem.** For ten variables of this shape two landed rows held a definition: the initializer row, and the game function that uses the variable. A program can have only one. This kit takes five of them; the other five need a proof for the library copies in their units and follow in C_ATEXIT_2. The object of the game function also holds the initializer and the exit function, with the right literal, variable and address.

**Fix.** The game function's file is the unit. The five initializer rows become Option S thin rows of it, and their exit functions include it directly. The game functions are only read, not changed. The number in the compiler's name `_$E...` counts the functions of the file, so it differs in two pairs.

| Variable | Address | Initializer, name | Exit function, name | Unit |
|---|---|---|---|---|
| TITLE_NAME ("EXPRESSIONS TITLE") | 0x013B8C60 | 0x0121AE9C `_$E1` | 0x0122917A `_$E2` | 0x005F59C7 |
| CLOSED_STRING_NAME | 0x013BAD8C | 0x0121EE30 `_$E1` | 0x01229A80 `_$E2` | 0x00761C00 |
| LINE_STRING_NAME | 0x013BAD90 | 0x0121EE50 `_$E4` | 0x01229A90 `_$E5` | 0x00761C00 |
| TEXT_TO_SAY | 0x013BB690 | 0x01221980 `_$E1` | 0x0122A2D0 `_$E2` | 0x00926060 |
| SIT_ON_FLOOR_ANIM_NAME | 0x013BB6EC | 0x01221B20 `_$E2` | 0x0122A3B0 `_$E3` | 0x009392A0 |

The unit rows and the five texts come from the research of RS5 (name_risk/research/RS5, SPLIT_VARIABLES.tsv and thin/); here the texts keep the name evidence of the present rows as well, and every function was compared again. Another variable, STrapCycle (0x013BAE00), has this form already: 0x0121F074 is a thin row of 0x00788198. Its exit function 0x01229BA8 includes 0x00788198 directly.

**How all 60 variables of the two kits were checked.** The address of each was searched in the code section of Fable.exe, every landed row at such a place was compiled, and its object was read: does it define the variable, or only declare it? Besides the initializer rows, eight rows define one: the four units of the table, 0x00788198, and the three units of C_ATEXIT_2 (0x00590F0B, 0x005AC10E, 0x00682810), with 0x0058F016 as a ninth for TITLE_NAME 0x013B8B4C. The others declare it. Three rows showed no symbol for the variable: 0x00765D90, 0x0098ACF0 and 0x0082BA00. None of them uses it. In 0x00765D90 and 0x0082BA00 the place lies behind the end of the row's function, in a function without a row; in 0x0098ACF0 the four bytes are the distance of a call.

**Left for C_ATEXIT_2.** The exit functions 0x01228EEC, 0x01228F4D, 0x01228F57, 0x01228F61 and 0x01229250 and their initializers 0x0121A8C1, 0x0121A9A9, 0x0121A9C6, 0x0121A9E3 and 0x0121DFE0.

## 3. Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 60 are equal, and in each function every address (literal, variable, constructor or destructor, exit function, `_atexit`) is the one in Fable.exe. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (50 callers) and 0x0099B510 `CWideString::~CWideString` (five callers).

**Counts.** 30 of the 35 rows of entries 195 and 238 of plan C3; the last five are in C_ATEXIT_2, so neither entry is closed until then. The other 30 rows are in no plan entry.

**Tests.** The old tests called `Invoke`. The 55 new ones are models: they show that a static object of this shape is destroyed once, by its destructor, and they do not run the row's code. The old ones did run it, but with a stand-in object and a stand-in destructor. What proves the row itself is the comparison with Fable.exe: gate step 4 does it for the bytes. Gate step 4c (call targets) leaves rows that only include another file out, all 60 here; their addresses were compared by two scripts of this lane (logs/own_functions.txt), by the coordinator, and by the build against the object of HEAD (LEAFEQ.tsv). The tests of the five initializer rows are not changed. All 60 pass.

**Left.** The names g_CCharString_013bad28 and g_CCharString_013bafcc are made from an address. No source found so far names the strings.

**Two authors.** Account B wrote 25 of these rows independently (0x012299B0 to 0x0122AA60, the ones added for the CCharString destructor), with the same form and the same initializer in each; two of the 25 (0x0122A2D0 and 0x0122A3B0) include the game function now. The texts here are this lane's.

**Copies.** Eleven rows (five initializers, six exit functions) include the file of a game function, so their objects hold everything that file's object holds. No copy in them differs from its landed home, on the final objects (pk_all). Each object was also compared with the object of its unit at HEAD: the same functions with the same bytes; only the compiler's number for the file's anonymous namespace and for a few jump labels differs (logs/unit_objects.txt). So no copy is gained.

| Unit | Rows of the kit | Functions besides the row's own | of these equal to a known home | with no known home |
|---|---|---|---|---|
| 0x005F59C7 | 0x0121AE9C, 0x0122917A | 128 | 35 | 93 |
| 0x00761C00 | 0x0121EE30, 0x0121EE50, 0x01229A80, 0x01229A90 | 17 | 9 | 8 |
| 0x00926060 | 0x01221980, 0x0122A2D0 | 31 | 11 | 20 |
| 0x009392A0 | 0x01221B20, 0x0122A3B0 | 46 | 14 | 32 |
| 0x00788198 | 0x01229BA8 | 2 | 1 | 1 |

The numbers are read from the initializer row (0x01229BA8: from the row itself). Read from an exit row, one more has no known home: the initializer's `_$E...`, a name that stands at several addresses. The objects of the other 49 exit rows hold only the initializer besides the exit function, no copy.

**Selection.** The gate's selection report lists all 55 exit functions as NODUPLICATES -> ANY. That is no change of a shared function: the old text defined a global function per row, now each is the compiler's own static function `_$E...`, which no other object can see. No line in HOME_CHANGE.tsv.

**Homes of the 60 new own names** (added by account A for the queue's README rule). All are static `_$E<n>` functions, private to their object; no other object can name or hold a copy of them. Homes: 0x0121AE9C, 0x0121EE30, 0x0121EE50, 0x01221980, 0x01221B20, 0x01228AE7, 0x01228EBA, 0x01228EC4, 0x01228ECE, 0x01228F25, 0x01228F2F, 0x01228F39, 0x01228F43, 0x01228F6B, 0x01228F75, 0x01228FA7, 0x01228FCF, 0x0122917A, 0x01229550, 0x012295E0, 0x012299B0, 0x012299D0, 0x01229A80, 0x01229A90, 0x01229AA0, 0x01229AD0, 0x01229B60, 0x01229B70, 0x01229B94, 0x01229B9E, 0x01229BA8, 0x01229F10, 0x01229F20, 0x01229F90, 0x01229FA0, 0x01229FB0, 0x0122A1C0, 0x0122A1E0, 0x0122A1F0, 0x0122A250, 0x0122A260, 0x0122A270, 0x0122A280, 0x0122A290, 0x0122A2A0, 0x0122A2B0, 0x0122A2C0, 0x0122A2D0, 0x0122A370, 0x0122A380, 0x0122A390, 0x0122A3A0, 0x0122A3B0, 0x0122A3D0, 0x0122A3E0, 0x0122A4A0, 0x0122A5A0, 0x0122A690, 0x0122A870, 0x0122AA60.

**Files of the kit.**
- LEFT.tsv, two lines: the old own name `_$E1` of 0x0121EE50 and 0x01221B20 stands as text in other initializer rows too, so the builder did not delete anything for it. Nothing is left behind: the binding table has no `_$E1` line at all, and the two own-name lines of self_symbols.tsv are replaced (`_$E4`, `_$E2`).
- RESIDUAL_OK.tsv, two lines. The text search for the old stand-in `AutoTinyThunkTarget::Invoke_0099b510` hits one test outside the kit; no landed row's object holds the name. The search for `_$E1` (old own name of 0x0121EE50 and 0x01221B20) hits many files; each hit is the `_$E1` of that file, another function.
- EXPECTED_MOVES.tsv, 99 lines. 53 exit functions and 46 variables had two spellings and have one now. So 53 of the 60 rows go to the tracker status "standin", as the `_$E` rows that landed before; the name is the compiler's own and there is no better one. The tracker counts an exit function `_$E...` as a stand-in, as it does for the 37 landed ones of this form, because the name says nothing about the variable; the row's comment names it.
- SELF_MULTI_OK.tsv, 60 lines: the compiler numbers these functions in each file from 1, so names like `_$E2` stand at many addresses; they are not visible outside their object.

**Checks.**
- Own functions: see Bytes. The build also compared each with the object of HEAD (LEAFEQ.tsv).
- Behaviour tests on the staged kit: 60 PASS (logs/kit_tests.log). Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 60 rows, exit destructors and initializers of static strings come from the unit that defines the string
- Body: the compiler makes an exit function for each static CCharString or CWideString. The 55 exit rows include the file that defines the static and have no code of their own. Five variables that two rows defined have one definition less: their initializer rows include the game function that uses the variable. The function of every row keeps its bytes. No shared header and no game function changes.
