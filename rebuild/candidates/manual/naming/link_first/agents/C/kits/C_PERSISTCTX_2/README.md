# C_PERSISTCTX_2: the text loaders of CPersistContext stand in one file, 7 rows

Account C link-first kit, from A's table of the double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **One name with a double definition is cured**: line 355 (CleanOutLine) of A's table.
- **0x009BADD0 changes from pick-any to strong** (TO_STRONG.tsv).
- **Flags in the catalog:** the rows that include the file get its flags, /O2 /Oy /W3; the line of 0x009BA9D0 and 0x009BADD0 had the three flags twice and has them once now. The flags of the file itself do not change.
- **The empty text of CCharString** is reached through `GetAsCharArray` of fable_string.h in 0x009BB0D0; the row's own declaration of `NullChar` is gone. The same edit of the combined order is thereby done; these three rows left C_NR3P3_1 for this kit: 0x009BB0D0, 0x009BBCC0 and 0x009BC120.
- **Behaviour of the original that looks odd and stays**: `v.clear(` without the closing bracket gives the message about the semicolon; `v.resize(n` without it gives no message at all; a sub-component without a semicolon is reported and loaded all the same, and stays in the text.

## 1. What changes

7 rows. 0 functions take another name; the others keep theirs and only call by better names. No shared header is edited.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x009BB0D0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x009BB0D0 - -> /O2 /Oy /W3, 0x009BB110 - -> /O2 /Oy /W3, 0x009BBA40 - -> /O2 /Oy /W3, 0x009BBCC0 - -> /O2 /Oy /W3, 0x009BC120 - -> /O2 /Oy /W3, 0x009BA9D0 /O2 /Oy /W3 /O2 /Oy /W3 -> /O2 /Oy /W3, 0x009BADD0 /O2 /Oy /W3 /O2 /Oy /W3 -> /O2 /Oy /W3.

**Not a plain rename.** 0x009BBCC0 and 0x009BC120 held a strong CleanOutLine beside its row 0x009BB0D0 (line 355 of the table of the double definitions), with other bytes than Fable.exe has there, and a second text of the constructor 0x009BADD0. 0x009BB0D0 and 0x009BBA40 modelled string, parser and context with classes of their own. The kit has 7 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D874 | `CStringParser` | 1 | 1 | 0 | 1 | 0 | 0x009BA9D0 0x009BADD0 0x009BB0D0 0x009BB110 0x009BBA40 0x009BBCC0 0x009BC120 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009BADD0 | CEmitPersistContextParserCtor | none |
| 0x009BB0D0 | CCharString CCharStringData CPersistContext | none |
| 0x009BBA40 | CBasicString CCharString CCharStringData CCursorPos CPersistContext CPersistContext_TransferableComponentGenericType CStringParser | none |
| 0x009BBCC0 | CPersistContext_TransferableSubComponentGenericType | none |

**One file, 7 functions**, at 0x009BADD0, in the order of the source lines of lib_persist_context.cpp (FableWin.pdb): the constructor (6-8), Init (33-44), CleanOutLine (196-208), TransferVectorLoadText (230-388), TransferObjectLoadText (405-427), TransferSubComponentLoadText (441-495) and TransferVectorOfSubComponentsLoadText (500-584). The other functions of that source file are not touched.

**The constructor.** lib_persist_context.cpp has four constructors; this one is `CPersistContext(CStringParser& parser, void (__fastcall* error_handler)(const CCharString&), bool use_defaults, const CDefinitionManager* pdef_manager, const CSymbolMap* psymbols, CCharString* pstring_to_clear)`. Its body is one call of Init with the same six parameters, as FableWin.pdb has it. The template that only wrote the constructor out in 0x009BADD0 is gone, and the row changes from pick-any to strong (TO_STRONG.tsv): it is an ordinary function of the .cpp. The only other landed objects that hold a copy are 0x009BBCC0 and 0x009BC120, both in this kit; the 24 other users call it.

**CleanOutLine.** Fable.exe has it at 0x009BB0D0. Six landed rows in other files call it; in this file TransferVectorLoadText calls it in three places and TransferVectorOfSubComponentsLoadText in one, and everywhere else the loaders expand it. The one text gives all of that: the bytes of 0x009BB0D0, the same calls and the same expansions.

**No device.** What is called and what is expanded comes out right by itself; no row has a flag or an Inline-budget line.

**Tests.** All 7 tests are written anew and link their row; the old ones called models of their own. The loaders are tested with marked texts: the parts in braces have to be blank afterwards. Every case also asks that nothing else in the context changes, that the parser of the context stands where it stood, and that every string and every parser that the function makes is given back once. The cases of the old tests are kept (every command, every message, SingleTransfer, no string to clean, Finished set at the start). 46 controls, each with one error in the row, all fail.

**Comments.** The head comments name the source lines of FableWin.pdb.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 7 slots of the 1 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- The other functions of lib_persist_context.cpp keep their files.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 7.
- Behaviour tests (`logs/kit_tests.log`): 7 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 7 rows pass, 0 stop.
- Call targets (step 4c): C_PERSISTCTX_2: 332 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PERSISTCTX_2: 7 rows read, 102 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 7 row objects, 0 clashes; 4 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PERSISTCTX_2 renamed homes 4 call sites 39 groups to look at 0
- Local classes (`local_models.py`): 7 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 74 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x009BADD0, go from pick-any to strong: 1 with the reason in TO_STRONG.tsv (0x009BADD0).
- Full gate, all steps, on this stage: GATES_PASS on c0f9831067 (`logs/land_check.log`).

## Landing

- Queue subject: land: seven functions of lib_persist_context.cpp stand in one file, in the order of their source lines
- Body: The two loaders for components each held a second strong CleanOutLine beside its row 0x009BB0D0, with other registers, and a second text of the constructor. FableWin.pdb has all seven functions in lib_persist_context.cpp. They stand in one file now, on engine/CPersistContext.h and engine/CStringParser.h, with the parameters and locals of FableWin.pdb. No device is needed and no shared header changes.
