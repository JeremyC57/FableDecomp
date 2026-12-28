# C_CONSOLE_1: the console's history and its command lines stand on CConsole, 13 rows

Account C link-first kit, from the shared addresses that had more than one name. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **One home goes from strong to pick-any**, 0x009EEA10, with a line in HOME_CHANGE.tsv.
- **Used copies that differ from Fable.exe: none at HEAD, none with the kit** (usedcopies.py over the kit's objects). Copies that nothing uses: ResetHistory in 0x009EAB80, new, and `less<CCharString>` in 0x009EED20, as at HEAD, behind its home 0x0042AAB3 in the link order (link_order_first.tsv has the pair).
- **Two rows joined because of 0x009EED20:** the search itself and its other caller, 0x009EB430.
- **ResetHistory** is not the function that 0x009EAF80 calls, as the old text had it (see the paragraph on it below).

## 1. What changes

13 rows. 4 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_CONSOLE_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009EAC80 | `void CConsole_Retail::ScrollToHistoryBeginning(void)` | `void CConsole::ScrollToHistoryBeginning(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009EB220 | `CConsoleInputBase * CConsole_Retail::GetRegisteredConsoleInput(CCharString const &)` | `CConsoleInputBase * CConsole::GetRegisteredConsoleInput(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009EB260 | `void CConsole_Retail::SendMessageToUser(CCharString const &)` | `void CConsole::SendMessageToUser(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009EED20 | `std::_Rb_tree_node<std::pair<CCharString const, CCountedPointer<CConsoleInputBase>>> * ...` | `std::_Rb_tree_node<std::pair<CCharString const, CCountedPointer<CConsoleInputBase>>> * std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<CConsole...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x009EAF80 | `void CConsole::AddCommandLineToHistory(CConsoleCommandLine const &)` | 0x009EB260 |

**Not a plain rename.** The rows wrote CConsole, CConsoleCommandLine, the list and the map of inputs out by hand. 0x009EB260 stood under the made-up class CConsole_Retail, and 0x009EAF80 called 0x009EAC80 by the name ResetHistory, while the row of 0x009EAC80 is ScrollToHistoryBeginning: one address with two names. 0x009EED20, the search in the map of inputs, had two as well: its own row wrote it without the template, its two callers called it `find` of a made-up class CInputMap. The kit has 13 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0129C400 | `CConsoleCommandLine` | 1 | 1 | 0 | 1 | 0 | 0x009EAF80 0x009EB260 0x009EEA10 |

**Renamed homes.** 1 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x009EB260 | `?SendMessageToUser@CConsole_Retail@@QAEXABVCCharString@@@Z` | `?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009EA4F0 | CCharString CConsoleCommandLine | none |
| 0x009EA5A0 | CCharString CConsole CConsoleCommandLine CRetailList iterator node | none |
| 0x009EA660 | CCharString CConsole CConsoleCommandLine CRetailList iterator node | none |
| 0x009EA980 | CCharString CConsole CConsoleCommandLine CRetailList iterator node | none |
| 0x009EA9E0 | CCharString CConsole CConsoleCommandLine CRetailList iterator node | none |
| 0x009EAB80 | CCharString CConsole CConsoleCommandLine CRetailList iterator node | none |
| 0x009EAC80 | CCharString CConsoleCommandLine CConsole_Retail _List_iterator _List_node _List_node_base bidirectional_iterator_tag input_iterator_tag list | none |
| 0x009EAF80 | CCharString CConsole CConsoleCommandLine CTBaseSingleton _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _STLP_alloc_proxy allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag list | none |
| 0x009EB220 | CCharString CConsoleInputBase CConsole_Retail CInputMap CInputPointer SInputNode | none |
| 0x009EB260 | CCharString CCharStringData CConsoleCommandLine CConsole_Retail | none |
| 0x009EB430 | CBaseClassLine CCharString CCharStringData CConsole CConsoleInputBase CInputIterator CInputMap CInputPointer CParsedItem CStringParser SInputNode | none |
| 0x009EED20 | CBasicString CCharString CCharStringData _Identity _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CConsole.h | FABLE_RETAIL_CCONSOLE_HISTORY | CConsole.h: CommandLineHistory, VisibleHistoryStart, VisibleHistoryFinish and HistoryPos with the types of all three PDBs, at the same offsets, and the declarations of the eight private members that work on them | 0x009EA4F0 0x009EA980 0x009EA9E0 0x009EAB80 0x009EAC80 0x009EAF80 0x009EB260 |
| engine/CConsoleCommandLine.h | FABLE_RETAIL_CCONSOLECOMMANDLINE_RESET_DECL | CConsoleCommandLine.h: Reset() is declared only, for the file that holds the function | 0x009EA4F0 |
| engine/CConsoleCommandLine.h | FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY | CConsoleCommandLine.h: the body of the constructor from a CCharString, as an inline function | 0x009EB260 0x009EEA10 |

**The names and the access letters** stand in all three PDBs for the twelve functions of the two classes. SendMessageToUser and the constructor are public, the other ten are private. FableWin.pdb has the ten functions of CConsole in lib_console2.cpp in the order of its lines, so they stay strong.

**0x009EEA10, the constructor of CConsoleCommandLine from a CCharString, is an inline function.** FableWin.pdb has it at 0x030AC600 on line 235 of lib_console2.hpp, behind the default constructor (223) and the copy constructor (229). Fable.exe has it expanded in 0x009EB260. It goes from strong to pick-any, with a line in HOME_CHANGE.tsv.

**0x009EA4F0, CConsoleCommandLine::Reset, shares its file with 0x009EA5A0 and 0x009EA660.** FableWin.pdb has it in lib_console2.cpp, lines 401-405, before ResetCommandLineBuffers (1271) and RevertToUserEntry (1280): an ordinary function that Fable.exe has expanded in the two others. The file of 0x009EA4F0 holds the three, the two others include it. Reset stays strong. With the inline form of the header the two rows would each write a pick-any copy beside the strong home; at HEAD this did not show, because their own classes gave Reset another access letter.

**0x009EAF80, 0x009EAB80 and ResetHistory.** The callee 0x009EAC80 had two names: its own row is ScrollToHistoryBeginning, this row called it ResetHistory. FableWin.pdb's copy of AddCommandLineToHistory (0x030ADF80) calls size, pop_back, push_front and ScrollToHistoryBeginning, and the row does the same now. ResetHistory is another function: it sets the history position to begin() (FableWin 0x030AF410). SetHistoryMode calls it first (FableWin 0x030AEF31). Fable.exe has it expanded in 0x009EAB80, and its own copy is 0x009EAA40.

**0x009EB220 and 0x009EB430 share one file.** FableWin.pdb has RunCommandLine in lib_console2.cpp, lines 1326-1351, and GetRegisteredConsoleInput right behind it, 1357-1364. Fable.exe has the second expanded in the first. Both rows had a helper `FindInput` around the map's search; it is gone. RunCommandLine stands on engine/CConsole.h, engine/CStringParser.h and engine/CParsedItem.h as they are; its own five classes are gone. Its call of the input's second virtual function has the name ProcessCommandLine now, which returns a bool that nobody reads and takes the console by reference; the row called it Execute.

**0x009EED20, the search in the map of inputs,** has the name of STLport 4.6 now: `_M_find<CCharString>`, a member template of the tree (stl/_tree.h), as 19 other searches in the binding table. No PDB has it; it has a line in descriptive_names.tsv. Its two callers are in this kit and call it by this name, so the address has one name. The function comes from stlport/fable_map.h, like the row 0x00756350. The callers only see its declaration, so their objects hold no copy of it and none of the compare of the keys.

**0x009EC710, RunTextCommand,** was claimed with these rows. It stands on the shared classes already and needs no change, so it is not in the kit.

**Tests.** All thirteen tests are written anew; the old ones were models that did not link the row. They call the function by an alternate linker name and stop at any call that is not expected. The history tests compare the whole console and all nodes before and after the call. 39 controls were run, each with one error in the function or in the shared header, and the tests failed on every one of them. Two of them give the dropped node back never and twice. The test of RunCommandLine runs known commands, unknown ones, empty lines and lines that do not begin with a name; that of the search looks up every key, the first of two equal ones, a string without data, and keys that are not there.

**Comments.** The head comments name the PDBs, the source lines, the callees by their shared names, and what is expanded.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 1, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 3 slots of the 1 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 13 compiled rows differs from its home, the landed rows that run with the kit included.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x009EED20

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x009EB260: 0x009EB590.
- 0x009EAA40 is ResetHistory (nine bytes: the history position is set to begin()). It has no row, so 0x009EAB80 has it `inline`.
- FableWin.pdb's copies go through six more small functions of the two classes: IsUserEntry, IsGuessMode, IsHistoryMode, CopyBackBufferToFrontBuffer, UnsetGuessMode and UnsetHistoryMode. The rows read and write the members in their place. Fable.exe has them expanded, and none of them has a row.
- CConsoleCommandLine::SetString (lib_console2.cpp 428) is an ordinary function in FableWin.pdb and stays inline in the header, as at HEAD; so does Reset for 0x009EC710, which has both expanded and belongs into the same file.
- CConsoleCommandLine::GetString (lib_console2.cpp 383-385) is expanded twice in 0x009EB430; its own copy 0x009EA4B0 has no row.
- The other rows of CConsole with a class of their own are not in this kit.
- Three calls stand in functions of Fable.exe that have no row: 0x0051EA16 calls 0x009EB260 (behind the end of 0x0051E800), 0x009EF085 and 0x009EF385 call 0x009EED20 (behind the ends of 0x009EEFD0 and 0x009EF360).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 13.
- Behaviour tests (`logs/kit_tests.log`): 13 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 13 rows pass, 0 stop.
- Call targets (step 4c): C_CONSOLE_1: 59 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_CONSOLE_1: 13 rows read, 7 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 13 row objects, 0 clashes; 6 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 1; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_CONSOLE_1 renamed homes 5 call sites 27 groups to look at 3
- Local classes (`local_models.py`): 13 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 102 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- After the pre-check two comment lines were corrected, in the source of 0x009EAC80 (its caller) and in engine/CConsole.h (0x009EA4F0 joins the list of rows); no code line changed. The full gate runs on the corrected text.
- **Selection change (step 7d).** 1 homes, 0x009EEA10, go from strong to pick-any: 1 with the reason in HOME_CHANGE.tsv (0x009EEA10).
- Full gate, all steps, on this stage: GATES_PASS on 571d261cd7 (`logs/land_check.log`).

## Landing

- Queue subject: land: ten functions of CConsole, two of CConsoleCommandLine and the search in its map of inputs stand on the shared classes, with the names and access letters of the PDBs (13 rows)
- Body: Reset() of the command line shares its file with the two functions that have it expanded. The rows stood under a class CConsole_Retail or on a CConsole of their own, with hand-written lists, maps and strings. They stand on engine/CConsole.h now, whose history members are the STLport list and the list iterators of the PDBs. The text constructor of CConsoleCommandLine moves into its header, where FableWin.pdb has it.
