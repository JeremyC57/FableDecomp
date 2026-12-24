# C_ATEXIT_1: 70 rows, the exit destructors of 60 static strings come from the unit that defines the string, and ten initializers too

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02, second part (35 rows), and 25 more rows of the same shape that main added because they are the last callers with a stand-in name of the CCharString destructor. Ten initializer rows join them (second section). Every row's own function keeps its bytes.

## 1. The 60 exit functions

**Problem.** For a static string, the compiler makes two functions: one constructs it at start, one destroys it at exit. The 60 exit functions (0x01228AE7 to 0x0122AA60) stood as separate rows, with a made-up object `g_AutoTinyThunkObject_...` and a made-up method `Invoke`.

**Fix.** Each row is now an Option S thin row: comments and one include of the row that defines the static (ruling R1 of PLAN4, precedent 0x0121A2DC / 0x01228AF1). The compiler makes the function there, as `_$E2` in most files. For 49 rows the included file is the initializer row, which the kit does not change; for eleven it is a game function (second section). In a link by units each pair is one object; in a link by rows both objects define the static, the known LNK2005 of this form.

**Evidence.** 58 of the 60 statics have an exit procedure in Ego_r.pdb and FableWin.pdb that names them; each row's comment quotes it. The statics of 0x012299B0 and 0x0122A1C0 have none; they keep the landed names g_CCharString_013bad28 and g_CCharString_013bafcc ("%%%NULL"). 55 destroy a CCharString (0x0099EAE0), five a CWideString (0x0099B510). NBankFileManager::SymbolHeaderDir (0x013CA7D4) gets its first line in the binding table through 0x0122A690.

## 2. Ten variables that were defined twice

**Problem.** For ten of the 60 variables two landed rows held a definition: the initializer row, and the game function that uses the variable. A program can have only one. The object of the game function also holds the initializer and the exit function, with the right literal, variable and address.

**Fix.** The game function's file is the unit. The ten initializer rows become Option S thin rows of it, and the ten exit functions include it directly. The game functions are only read, not changed. The number in the compiler's name `_$E...` counts the functions of the file, so it differs in four pairs.

| Variable | Address | Initializer, name | Exit function, name | Unit |
|---|---|---|---|---|
| TITLE_NAME ("ITEMS TITLE") | 0x013B8B4C | 0x0121A8C1 `_$E1` | 0x01228EEC `_$E2` | 0x00590F0B |
| WEAPONS_SUBTITLE | 0x013B8B70 | 0x0121A9A9 `_$E1` | 0x01228F4D `_$E2` | 0x005AC10E |
| CLOTHES_SUBTITLE | 0x013B8B74 | 0x0121A9C6 `_$E4` | 0x01228F57 `_$E5` | 0x005AC10E |
| ITEMS_SUBTITLE | 0x013B8B78 | 0x0121A9E3 `_$E7` | 0x01228F61 `_$E8` | 0x005AC10E |
| TITLE_NAME ("EXPRESSIONS TITLE") | 0x013B8C60 | 0x0121AE9C `_$E1` | 0x0122917A `_$E2` | 0x005F59C7 |
| UNKNOWN_THREAT_OPINION_SOURCE | 0x013BA898 | 0x0121DFE0 `_$E1` | 0x01229250 `_$E2` | 0x00682810 |
| CLOSED_STRING_NAME | 0x013BAD8C | 0x0121EE30 `_$E1` | 0x01229A80 `_$E2` | 0x00761C00 |
| LINE_STRING_NAME | 0x013BAD90 | 0x0121EE50 `_$E4` | 0x01229A90 `_$E5` | 0x00761C00 |
| TEXT_TO_SAY | 0x013BB690 | 0x01221980 `_$E1` | 0x0122A2D0 `_$E2` | 0x00926060 |
| SIT_ON_FLOOR_ANIM_NAME | 0x013BB6EC | 0x01221B20 `_$E2` | 0x0122A3B0 `_$E3` | 0x009392A0 |

The unit rows and the ten texts come from the research of RS5 (name_risk/research/RS5, SPLIT_VARIABLES.tsv and thin/); here the texts keep the name evidence of the present rows as well, and every function was compared again. An eleventh variable, STrapCycle (0x013BAE00), has this form already: 0x0121F074 is a thin row of 0x00788198. Its exit function 0x01229BA8 includes 0x00788198 directly.

**How all 60 were checked.** The address of each variable was searched in the code section of Fable.exe, every landed row at such a place was compiled, and its object was read: does it define the variable, or only declare it? Besides the units of the table, two rows define one: 0x0058F016 (below) and 0x00788198 (above). Three rows showed no symbol for the variable: 0x00765D90, 0x0098ACF0 and 0x0082BA00. None of them uses it. In 0x00765D90 and 0x0082BA00 the place lies behind the end of the row's function, in a function without a row; in 0x0098ACF0 the four bytes are the distance of a call.

**Still split.** 0x013B8B4C (TITLE_NAME) keeps a second definition: 0x0058F016 uses the variable too and defines it in its own file. One of the two functions has to become part of a larger unit first.

## 3. Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 70 are equal, and in each function every address (literal, variable, constructor or destructor, exit function, `_atexit`) is the one in Fable.exe. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Names this kit helps to close.** 0x0099EAE0 `CCharString::~CCharString` (55 callers) and 0x0099B510 `CWideString::~CWideString` (five callers).

**Counts.** Entries 195 and 238 of plan C3 (35 rows); the other 35 rows are in no plan entry.

**Tests.** The old tests called `Invoke`. They are models of the behaviour now: the static is destroyed once, by its destructor. They do not link the row object. The tests of the ten initializer rows are not changed. All 70 pass.

**Left.** The names g_CCharString_013bad28 and g_CCharString_013bafcc are made from an address. No source found so far names the strings.

**Two authors.** Account B wrote 25 of these rows independently (0x012299B0 to 0x0122AA60, the ones added for the CCharString destructor), with the same form and the same initializer in each; two of the 25 (0x0122A2D0 and 0x0122A3B0) include the game function now. The texts here are this lane's.

**Copies.** COPIES

**Checks.**
- Own functions: see Bytes. The build also compared each with the object of HEAD (LEAFEQ.tsv).
- Behaviour tests on the staged kit: 70 PASS (logs/kit_tests.log). Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 70 rows, exit destructors and initializers of static strings come from the unit that defines the string
- Body: the compiler makes an exit function for each static CCharString or CWideString. The 60 rows include the file that defines the static and have no code of their own. Ten variables that two rows defined have one definition less: their initializer rows include the game function that uses the variable. The function of every row keeps its bytes. No shared header and no game function changes.
