# C_NULLCHAR_1: the console and the generic variable stand on their shared classes, 7 rows

Account C link-first kit, from the shared addresses that had more than one name. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **CConsole as a friend of two classes** is a conclusion from the code, not a PDB fact (section 2).
- **GetString and ReadFromParserAsString are `inline`** although the PDBs have them as ordinary functions (section 3).

## 1. What changes

7 rows. 3 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NULLCHAR_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009EB2C0 | `void CConsole_Retail::SetHelpBarString(void)` | `void CConsole::SetHelpBarString(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009EB590 | `void X_009eb590::CConsole::ConsoleConsoleListContainingString(X_009eb590::CConsole &, X...` | `void CConsole::ConsoleConsoleListContainingString(CConsole &, std::vector<CGenericVar> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A64230 | `bool CGenericVar::ReadFromParserAsBool(CStringParser &)` | `bool CGenericVar::ReadFromParserAsBool(CStringParser &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00442770 | `void std::vector<float>::resize(unsigned int, float const &)` | 0x007020D0, 0x00887830 |
| 0x004428F0 | `void std::vector<long>::resize(unsigned int, long const &)` | 0x00887830 |
| 0x0099EAE0 | `CCharString::~CCharString(void)` | 0x009EB590 |
| 0x0099EC30 | `CCharString::CCharString(CCharString const &)` | 0x009EB590 |
| 0x0099ED10 | `CCharString CCharString::GetAsLowerCase(void) const` | 0x009EB590 |
| 0x009EB220 | `CConsoleInputBase * CConsole::GetRegisteredConsoleInput(CCharString const &)` | 0x009EB2C0 |
| 0x009EB260 | `void CConsole::SendMessageToUser(CCharString const &)` | 0x009EB590 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x009EB2C0, 0x009EB590, 0x00A63DB0, 0x00A64230 |

**Not a plain rename.** Each function was right in its own row, but the row wrote its classes out by hand, and so two shared addresses had several names: 0x0129AAF4, `CCharString::NullChar`, and 0x00442770, the resize of a vector of 4-byte values. CConsole::SetHelpBarString stood under a class `CConsole_Retail`, and the list command under a namespace `X_009eb590`. The kit has 7 rows.

**Renamed homes.** 3 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x009EB2C0 | `?SetHelpBarString@CConsole_Retail@@QAEXXZ` | `?SetHelpBarString@CConsole@@AAEXXZ` |
| 0x009EB590 | `?ConsoleConsoleListContainingString@CConsole@X_009eb590@@SIXAAU12@ABU?$vector@UCGenericVar@X_009eb590@@@std@2@@Z` | `?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z` |
| 0x00A64230 | `?ReadFromParserAsBool@CGenericVar@@QAE_NAAVCStringParser@@@Z` | `?ReadFromParserAsBool@CGenericVar@@IAE_NAAVCStringParser@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x007020D0 | CArray CDataInputStream CMemoryDataInputStream | COpinionSet |
| 0x00887830 | CArray CBlendedEnvironmentTheme CIDrawEnvironmentTextureSet | none |
| 0x009EB2C0 | CBaseClassLine CCharString CCharStringData CConsoleInputBase CConsole_Retail CParsedItem CStringParser | none |
| 0x009EB590 | CCharString CCharStringData CConsole CConsoleInputBase CGenericVar Iterator Node vector | none |
| 0x00A63DB0 | CGenericVar CParsedItem CStringParser | CGenericVarRef |
| 0x00A64230 | CGenericVar CGenericVarRef CParsedItem CStringParser | none |
| 0x00A64360 | CCharString CGenericVar CStringParser | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CConsole.h | FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS | CConsole.h: RegisteredConsoleInputs as the map type of all three PDBs, at the same offset, and the declarations of SetHelpBarString, GetRegisteredConsoleInput, SendMessageToUser and ConsoleConsoleListContainingString | 0x009EB2C0 0x009EB590 |
| engine/CConsoleCommandBase.h | FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE | CConsoleCommandBase.h: CConsole as a friend of CConsoleInputBase. A conclusion, see section 2 | 0x009EB2C0 0x009EB590 |
| engine/CConsoleCommandLine.h | FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING | CConsoleCommandLine.h: the private GetString, inline, and CConsole as a friend. See sections 2 and 3 | 0x009EB2C0 |
| engine/CGenericVar.h | FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS | CGenericVar.h: the five protected readers, one per type, and the public ReadFromParser, all with the names and access letters of all three PDBs | 0x00A64230 0x00A64360 |

**The names.** 0x009EB2C0 is `?SetHelpBarString@CConsole@@AAEXXZ` (it stood under a class CConsole_Retail), 0x009EB590 is `?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z`, and 0x00A64230 is protected: `?ReadFromParserAsBool@CGenericVar@@IAE_NAAVCStringParser@@@Z`. This one and the public ReadFromParser (0x00A64360) stand in all three PDBs. The callee 0x009EB220 is CConsole::GetRegisteredConsoleInput; 0x009EB2C0 was the only row with its old name.

**Friends are a conclusion.** The PDBs record no friends. In the class records of Ego_r.pdb and FableWin.pdb GetHelp and GetName of CConsoleInputBase are protected and GetString of CConsoleCommandLine is private, and CConsole derives from neither class. Yet CConsole::SetHelpBarString calls GetHelp (slot 4, 0x009EB3D8) and copies the command line's string (0x009EB2C8 to 0x009EB2D0), and the list command 0x009EB590 reads the inputs' names. So CConsole is a friend of both classes here, each under a switch.

**Two small functions stay `inline` for now.** CConsoleCommandLine::GetString (lib_console2.cpp 383-385 in FableWin.pdb) and CGenericVar::ReadFromParserAsString (lib_generic_var.cpp 152-154) are ordinary functions of their .cpp files. Fable.exe holds them expanded in SetHelpBarString and in ReadFromParser. Their own copies in Fable.exe are 0x009EA4B0 and 0x00A64190; neither has a row yet. See "Open work".

**0x007020D0** reads through the shared CMemoryDataInputStream; the two stream classes in its text are gone.

**0x00887830** uses the shared CBlendedEnvironmentTheme and CIDrawEnvironmentTextureSet; its own CArray is gone.

**0x009EB590** takes the existing switch FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, so that its copy of the tree step is the function 0x004292C0.

**Tests.** All seven tests are written anew; the old ones were models that did not link the row. Six link the row's object: they call the function by an alternate linker name and stop at any call that is not expected. The test of 0x009EB2C0 compiles the row's source instead, because the "(" string OPEN_BRACKET stands in an unnamed namespace, where no other object can reach it. 26 controls were run, each with one error in the function, and the tests failed on every one of them.

**Comments.** The head comments name the PDBs, the callees by their shared names, and where a small function is expanded.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 0 slots of the 0 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00442770, 0x009EB220, 0x009EB260.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00442770: 0x0043A380, 0x00BCD660; 0x004428F0: 0x0057CDB5, 0x005C770C, 0x00A86EA0, 0x00ABCF10, 0x00B094B0; 0x0099EAE0: 0x00591F62, 0x005DCF70, 0x006D41F0; 0x0099EC30: 0x005DCF70; 0x0099ED10: 0x009CCDF0; 0x0129AAF4: 0x00404720, 0x005DCF70.
- CConsoleCommandLine::GetString (0x009EA4B0) and CGenericVar::ReadFromParserAsString (0x00A64190) have no row yet, and are `inline` here. In CConsoleCommandLine.h the same holds for SetString (lib_console2.cpp 428) and Reset (lib_console2.cpp 401). The right form comes when the file lib_console2.cpp stands as one unit.
- 0x007020D0, COpinionSet::TransferBinaryIn, is strong as at HEAD. FableWin.pdb has it on a header line (tc_opinion_of_hero.hpp 58-63), so it is an inline function there.
- Two local classes stay, because no shared header exists: COpinionSet in 0x007020D0 and CGenericVarRef in 0x00A63DB0.
- 0x00442770, the resize of a vector of 4-byte values: its own row is named as `std::vector<unsigned int>::resize`, while 0x0049BA70, 0x007020D0 and 0x00887830 call it as `std::vector<float>::resize`. It is not decided which of the two is right, or whether the linker of Fable.exe folded both into one. 0x00BCD660 has a third, wrong name for it, `?resize@?$CNativeVector12@M@@QAEXKABM@Z`, and follows in the kit C_FILLINSERT_1.
- 0x009EB220 (GetRegisteredConsoleInput) and 0x009EB260 (SendMessageToUser) are called here with their PDB names, but their own rows still say CConsole_Retail. They follow in the kit C_CONSOLE_1. The tracker therefore moves 0x009EB220 from split_unknown to split_fixable, a line in EXPECTED_ADD.tsv: at HEAD neither of its two names was a PDB name, now one is, and the other is that of its own row.
- 0x0129AAF4 (CCharString::NullChar) keeps two old names, from two rows that follow in the kit C_PARSERCTOR_1: `?g_emptyLiteral_0129aaf4@@3PADA` in 0x00404720 and `?Empty@NErase005dcf70@@3QBDB` in 0x005DCF70. 0x00404720 is a constructor on a header line (lib_string_parser.hpp 134) and becomes an inline function together with 0x00AE8D50; 0x005DCF70 needs the home of CAnimationEntry::operator= (0x00471A09) as a compiler-generated function.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 7.
- Behaviour tests (`logs/kit_tests.log`): 7 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 7 rows pass, 0 stop.
- Call targets (step 4c): C_NULLCHAR_1: 90 references, 0 BAD, 0 BAD VALUE, 5 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NULLCHAR_1: 7 rows read, 14 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 7 row objects, 0 clashes; 3 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NULLCHAR_1 renamed homes 3 call sites 1 groups to look at 0
- Local classes (`local_models.py`): 7 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 80 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on b6133be335 (`logs/land_check.log`).

## Landing

- Queue subject: land: two functions of CConsole, three of CGenericVar and CGenericVarRef, and one each of the blended environment theme and the opinion set stand on the shared classes (7 rows)
- Body: The rows wrote CConsole, CGenericVar, CStringParser, CCharString, the console inputs, the memory stream and the vector out by hand, and gave the empty string 0x0129AAF4 and the resize 0x00442770 names of their own. They stand on the shared headers now. CConsole::SetHelpBarString and the list command take their PDB names, CGenericVar::ReadFromParserAsBool its PDB access.
