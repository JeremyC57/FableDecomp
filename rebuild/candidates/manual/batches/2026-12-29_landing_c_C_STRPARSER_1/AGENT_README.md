# C_STRPARSER_1: the functions of lib_string_parser.cpp that share its helpers in one file, 16 rows

Account C link-first kit, from A's table of the double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe itself, on the built objects:** all 16 functions have its bytes and its target at every relocation (exe.py: `rows 16 equal to Fable.exe 16 other bytes 0 other target 0`; retail.sh, with exception tables, strings and unwind blocks: 16 EQUAL).
- **Two double definitions are cured**: CalcInQuotes (0x009BA5B0 held a second one) and SkipPastNewline (0x009BA390).
- **Five functions without a row are defined in the file**, because Fable.exe and FableWin.pdb have them there; see below.
- **Three shared headers get one new switch each**, off by default, declarations only: fable_string.h, engine/CParsedItem.h, engine/CStringParser.h.
- **0x009B9A20, SkipUntilString**: without a hit the cursor goes to one behind the terminating zero, as Fable.exe has it (`strlen(String) + 1`). AtEnd() would then read one letter behind the text. This is the original's behaviour and stays.

## 1. What changes

16 rows. No function and no call takes another name. Shared headers: 3 edited, 0 new; see below.


**Called names.** No called name changes.

**Not a plain rename.** The object of 0x009BA5B0 held a strong CalcInQuotes and the object of 0x009BA390 a strong SkipPastNewline beside the rows of these functions; the second one had other bytes than its row. Twelve rows modelled the parser with classes of their own; 0x009B9D70 and 0x009B9E00 took MoveStringPos and CalcInQuotes as forced inline bodies from switches of engine/CStringParser.h. The kit has 16 rows.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009B9940 | CBase CCharString CCharStringData CCursorPos CStringParser CStringParserCommentList SNode | none |
| 0x009B99C0 | CCharString CParsedItem CStringParser | none |
| 0x009B9A20 | CCharString CCursorPos CParsedItem CStringParser | none |
| 0x009B9AA0 | CCharString CCharStringData CCursorPos CStringParser | none |
| 0x009B9C00 | CCharString CCharStringData CCursorPos CStringParser | none |
| 0x009B9C60 | CCharString CCursorPos CStringParser _List_base _List_node _List_node_base _STLP_alloc_proxy allocator list | none |
| 0x009B9CE0 | CStringParser | none |
| 0x009B9EE0 | CCharString CCharStringData CCursorPos CParsedItem CStringParser | none |
| 0x009B9FC0 | CCharString CCharStringData CCursorPos CParsedItem CStringParser | none |
| 0x009BA1D0 | CCharString CCharStringData CCursorPos CStringParser | none |
| 0x009BA390 | CBase CCharString CCharStringData CCursorPos CStringParser CStringParserCommentList SNode | none |
| 0x009BA5B0 | CCursorPos CStringParser | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CParsedItem.h | FABLE_RETAIL_CPARSEDITEM_INITAS_DECL | InitAsSymbol and InitAsString(const char*, unsigned long) are declared | 0x009B9570 |
| engine/CStringParser.h | FABLE_RETAIL_CSTRINGPARSER_OWN_FILE | SkipUntilWholeString and six protected functions of lib_string_parser.cpp are declared, for that file | 0x009B9570 |

**One file, 16 functions**, at 0x009B9570 (CalcInQuotes), in the order of the source lines: ReadNextItemAsQuotedString (105-153), ReadLineAsString (183-191), ReadAsUHUGE (263-278), SkipUntilString (330-347), SkipUntilWholeString (351-376), SkipPastString (380-387), SkipPastWholeString (391-398), SkipWhitespace (402-422), SkipUntilWhitespace (426-441), SkipPastNewline (445-466), SkipPastNextItemIfIs (470-494), SetStringPos (498-502), CalcInQuotes (517-528), ReadNextNumber (534-569), ReadNextString (573-594) and ReadNextSymbol (598-611). The other landed functions of that source file stay in their own files.

**Statements and names from FableWin.pdb.** Parameters and locals have the names that this PDB gives (skip_next_item, pstring_end, no_chars_skipped, old_pos, working_string, is_float and so on); the statements follow its line table and the code of its debug build. Five error checks of the debug build (two in ReadNextItemAsQuotedString, one each in SkipPastNextItemIfIs, ReadNextNumber and ReadNextSymbol) leave nothing in Fable.exe and are not in the text.

**Five more functions of the same source file are defined, and they are no rows**: ReadStringBetween 0x009B95C0 (30 bytes), CharSeperatesString 0x009B96A0 (54), CParsedItem::InitAsSymbol 0x009B96E0 (31), CParsedItem::InitAsString(const char*, unsigned long) 0x009B9830 (31) and MoveStringPos 0x009B9980 (53). Fable.exe has each of them at that address and nothing refers to it, because the compiler expanded every call; the list of unreferenced functions (UNREFERENCED_INCOMPLETE_02.tsv) has all five. They are plain functions here, as in FableWin.pdb. All bytes and all call targets of the five are Fable.exe's (logs/five.out).

**Measured against Fable.exe.** exe.py: rows 16 equal to Fable.exe 16 other bytes 0 other target 0. retail.sh: 16 rows EQUAL.

**No device.** The forced inline helpers, `noinline`, `auto_inline(off)` and the casts of the old texts are gone, and nothing of the kind is new: no pragma, no inline control, no flag. Whether CalcInQuotes is called or expanded comes out right by itself in all 16 rows.

**Shared headers.** Only declarations behind new switches, off by default; nothing is taken away. Besides the two of the table, fable_string.h gets FABLE_RETAIL_CCHARSTRING_SETASSUBSTRING_DECL, which declares CCharString::SetAsSubString 0x0099EF40; 0x009B9570 sets it. The switches _MOVESTRINGPOS, _MOVESTRINGPOS_EGOD and _TOKEN_MOVE of engine/CStringParser.h, with their forced inline bodies, have no user any more after this kit.

**Tests.** All 16 tests are written anew and link their row; none of the old ones linked its row: 14 held a copy or a model of the function, the one of 0x009B9BA0 tried a function of another class (SerialiseGameState) and the one of 0x009B9C00 only printed its pass line. Every test compares all 40 bytes of the parser after the call, so a change of anything but the cursor shows. In the tests of 0x009B9EE0, 0x009B9FC0 and 0x009BA1D0 the strings that the row makes are counted: each one is given back once, and its text is read only while it lives. 0x009BA390 returns its one string to the caller: the test counts that one string is made and reads its text from the result, and the row must not call the destructor. 47 controls, each with one error in the row, all fail (logs/ctl.out). Three tests print the pass line that the catalog has for them (ALL_PASS_CALCINQUOTES, SERIALISE_GAMESTATE_OK, PASS_009b9c00).

**Comments.** The head comments name the source lines of FableWin.pdb.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 0 slots of the 0 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Three switches of engine/CStringParser.h (_MOVESTRINGPOS, _MOVESTRINGPOS_EGOD, _TOKEN_MOVE) have no user any more; they can go in a later header kit.
- The tests of the callers in other files are as they were.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 16.
- Behaviour tests (`logs/kit_tests.log`): 16 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 16 rows pass, 0 stop.
- Call targets (step 4c): C_STRPARSER_1: 53 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_STRPARSER_1: 16 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 16 row objects, 0 clashes; 8 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites in Fable.exe of 8 functions of the kit (`callkit.py`): 327 call sites, 1 group to look at: the calls at 0x0067DA20 and 0x0067DC54 (to 0x009B9E00) stand in code behind 0x0067D830 that has no row yet; the script gives them to the row in front of it. 0x0067D830 itself ends at 0x0067D9F8.
- Local classes (`local_models.py`): 16 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 44 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on a52669f3ac (`logs/land_check.log`).

## Landing

- Queue subject: land: sixteen functions of lib_string_parser.cpp stand in one file, in the order of their source lines
- Body: The rows of CStringParser that move the cursor each had a class of their own or forced inline helpers from the shared header, and two of them held a second strong definition: 0x009BA5B0 one of CalcInQuotes, 0x009BA390 one of SkipPastNewline. FableWin.pdb has them all in lib_string_parser.cpp. They stand in one file now, on engine/CStringParser.h and engine/CParsedItem.h, as FableWin.pdb has their statements, with its names for parameters and locals. No device is needed.
