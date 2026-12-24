# C_STRINGS_2: 31 rows, string functions, their last callers, a sort family and the font bank take their proper names

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02, third part, with the rows that account A's list of name-waiting callers adds. Every row's own function keeps its bytes. 27 rows are edited for their names; four more join because the wide-character typedef of engine/CFontBank.h reaches them (section 4). Three shared headers change: opt-ins that are off by default, and one typedef.

## 1. String functions (13 rows)

| Row | Is |
|---|---|
| 0x009A0390 | CBasicString<char>::SetString(unsigned long, char) |
| 0x009A0550 | CBasicString<char>::CBasicString(unsigned long, char) |
| 0x009A07A0 | CCharStringData::CCharStringData(long, char) |
| 0x009A07F0 | CCharStringData::CCharStringData(const char*, long) |
| 0x0099B070 | CWideString::FindCharPos(wchar_t) const |
| 0x0099B2A0 | CWideString::Sizeof() const |
| 0x0099E500 | CCharString::Sizeof() const |
| 0x0099F390 | CCharString::SetChar(long, char) |
| 0x00AA49D0 | C3DAnimFileXSequenceChunk::GetChunkDescription() const |

**0x009A07A0 and 0x009A07F0 are inline constructors of the shared header.** fable_string.h has both bodies in the class, so the rows make the compiler write them out, as 0x009EA2B0 does (a function in an unnamed namespace that uses the constructor and is never called). Evidence that they are inline functions of the class in retail:

- Fable.exe has CCharStringData(long, char) expanded in 0x0099EB40 (MakeOwnCopyOfDataOrEmptyString) and 0x0099F2E0 (LoadFromFile): both hold its call to 0x009A0390. It has CCharStringData(const char*, long) expanded in 0x0099EA60 (AllocStringData), with its call to 0x009A0300 (inline_places.py: FOUND for all three).
- FableWin.pdb lists the functions of lib_char_string.obj in source order: 1 to 66 are those of the .cpp file, 67 to 104 are only members of the template CBasicString<char> and small members of CCharStringData. The two constructors are 82 and 83.
- Ego_r.pdb has neither as a function of its own in that object file.
- The limit: all inline places are in this one object file, and no PDB has the two in another one.

0x0099EB40, 0x0099ED10, 0x0099F040 and 0x0099F400 keep their names and call the ones above under theirs.

**0x0099EB40 gets a compiler flag and loses two forced inlines.** Retail expands the constructor CCharStringData(long, char), and inside it CBasicString<char>(unsigned long, char), in the arm for an empty string. The landed row got that with two FABLE_FORCEINLINE constructors in local classes. Now it uses the classes of fable_string.h, whose constructors are plain C++, and the flag `/d2inlS49` (EXTRA_RULES, owner's decision of 2026-11-08: a flag on the one row comes before a keyword). Old flags: none in the catalog, so `/O2 /Oy /W3`; new: `/O2 /Oy /W3 /d2inlS49`.
- Without the flag the function has 113 bytes, retail has 169; twelve shapes in plain C++ do not give the split. Every value from S49 to S79 is equal, S40 to S48 and S80 are not; 49 is the smallest. `/d2inlT` is equal only in separate places (50 to 52, 76 to 120).
- The number is no evidence for retail's own setting. It says only that this compiler needs a larger limit here.
- The whole object was compared (pk_all): own function equal, the three copies that have a home (0x009A0190, 0x009A0430, 0x0099E9B0) equal, no class table. No other row includes this one.
- For the build the catalog line stood in a local commit of the build tree, never pushed and dropped afterwards; the gate takes it from CATALOG_EDITS.tsv.

Eight of the nine names are in the PDBs. 0x0099B070 is too, but the PDBs mangle the parameter as native wchar_t and this lane builds unsigned short; DESCRIPTIVE.tsv has the line, as for 0x00540320.

## 2. Callers of the string constructors (4 rows)

- 0x00438570 CPlayerGui::PeekGuiDef: the guard, the builder and the two stand-in functions are a CCharString, CGameDefinitionManager::Get (0x0044C6B0) and CDefinitionManager::GetDef<CPlayerGuiDef> (0x0043FF30). The static is CPlayerGui::PGuiDef.
- 0x00546140 NUISystem::CComponentContainer::AddTextLine: takes the global CWideString, CRGBColour and CCharString, as both PDBs spell it. The lookup is CBankFile::FindIndexBySymbol (0x009CCDC0), so what the row called a font pointer is the index of the font. Slot 143 is the AddTextLine overload that takes that index; the row called it AddText.
- 0x00699090 CGameCameraManager::SetAutomaticCameraControl: the guard is a CCharString; the thing comes from CBaseIntelligentPointer::GetPItem (0x00A01B50) and goes to PlayCameraSoundThroughObservedThing (0x00698A30).
- 0x006AC910: the string constructor's second parameter is `long`, as in its home 0x0099EBF0; the row had `int`.

## 3. The sort family of the symbol map (5 rows)

0x009E7E40 std::sort, 0x009E7D30 std::__introsort_loop, 0x009E7590 std::__insertion_sort, 0x009E6FA0 std::__linear_insert and 0x009E6D10 std::__unguarded_insertion_sort_aux, over `std::pair<CCharString, CSymbolMap::CSymbolInfo>` with `CCompareString<CSymbolMap::CSymbolInfo>`. The rows had four different made-up element types and two made-up comparators for the one instance. The engine is built with STLport 4.6 and the PDB builds with another library, so no PDB lists these functions; element and comparator are in the PDBs (CSymbolInfo in Ego_r.pdb: GroupName, EntryName, Val), and the names are STLport's on these types, as in the landed 0x009E66F0. In 0x009E7D30 the depth parameter is `int` instead of `long`: STLport's sort passes `__lg(last - first) * 2`, and 0x009E7E40 calls the loop under that name.

Account B wrote 0x009E6FA0 independently, with the same call; this kit takes the text of this lane, which has the whole family.

For the two callers of std::sort outside the kit, 0x009E7EC0 and 0x009E7EE0 (account B's): their stand-in calls `?TransferBoolHelper@@YIXPAX0_N@Z` and `?InnerActivate_009e7e40@@YIXPAUCInner@@PAXE@Z` go to 0x009E7E40, whose name is the Leaf line of that row from now on.

## 4. The font bank (5 rows, and 4 that the typedef reaches)

| Row | Is | Evidence |
|---|---|---|
| 0x009A0B00 | CFontBank::~CFontBank | FableWin.pdb (one PDB). The body stores the class table 0x0129AB38, whose type descriptor names CFontBank. The row stood under CInputProcessManager, whose destructor is 0x00A0D810. |
| 0x009A1090 | CStreamingFontBank::~CStreamingFontBank, on the shared headers | name unchanged |
| 0x009A0EA0 | CStreamingFontBank::GetFontMaxHeight() const | Ego_r.pdb, FableWin.pdb; slot 2 of the class table 0x0129AB54 |
| 0x009A14E0 | CStreamingFontBank::GetStringExtents(const wchar_t*, bool) const | both PDBs |
| 0x00AB7B00 | CStaticFontBank::GetStringExtents(const wchar_t*, bool) const | both PDBs |

- 0x009A0B00 is an Option S thin row (OPTION_S.tsv): comments and one include of 0x009A1090. The member lists of the class in both PDBs have ~CFontBank as a public virtual that is not compiler-generated, so the empty body stands in the class (FABLE_RETAIL_CFONTBANK_DTOR_INLINE), and the compiler emits it in the unit of the derived class's destructor. It turns from a strong definition into a pick-any one.
- 0x009A14E0 and 0x00AB7B00 were built with the native `__wchar_t` (`_W`) by the typedef FableFontWideChar in engine/CFontBank.h. This lane builds wide strings as unsigned short (`G`): owner's decision of 2026-10-29 (FINDINGS_LOG.md, "Owner decision REVERSED"; EXTRA_RULES.md). The typedef is `unsigned short` now. DESCRIPTIVE.tsv has a line for both.
- Four more rows are reached by the typedef; the build compiled each before and after (objeq_rename.py, logs/typedef_rows.txt):
  - 0x009A1140, 0x009A2000: text unchanged, object equal.
  - 0x00AB7C20: object equal. Its comment line `// Flags: default` goes, because the build tool cannot compare that text with the catalog, which has no flags for this row.
  - 0x009A3C20, the constructor: text unchanged. Its object holds the class table of CStreamingFontBank, whose slot 1 names GetStringExtents. In Fable.exe the table stands at 0x0129AB54, and slot 1, at 0x0129AB58, holds 0x009A14E0. With that one rename (`_W` to `G`) the object is equal, without it not. So it is a row of its own in the build's hand list, logs/HAND.tsv.
- Three rows include the header and do not use the type, so their preprocessed text is the same: 0x009A23E0, 0x01223F00 and 0x01223F60.

## Header changes

- fable_string.h: one opt-in in plain C++, `FABLE_RETAIL_CBASICSTRING_FILL`, off by default.
- engine/CFontBank.h: opt-in `FABLE_RETAIL_CFONTBANK_DTOR_INLINE`, off by default; the typedef.
- engine/CGameCameraManager.h: opt-in `FABLE_RETAIL_CGAMECAMERAMANAGER_SETAUTOMATICCAMERACONTROL`, one declaration, off by default.

## Evidence and state

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 31 are equal. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Counts.** Entries 191, 192, 219, 323, 325, 326, 327 and 331 of plan C3 (section 1); 226, 232, 233, 267, 269, 270 and 498 (section 2); 170 and 241 (0x009A0B00).

**Tests.** The behaviour tests of all 31 rows pass. Eight follow the new names or types: 0x0099B2A0, 0x0099E500, 0x00AA49D0, 0x00438570, 0x00699090, 0x009E6FA0, 0x009A0B00 and 0x009A0EA0.

**What kind each home is, and what step 6b says.** 20 rows get a new own name.

| Kind | Homes | Other landed rows with a copy of the name |
|---|---|---|
| Inline constructor of a shared header, pick-any | 0x009A07A0 | 0x0099EB40, 0x0099F2E0: identical |
| the same | 0x009A07F0 | 0x005ACEDA, 0x0099EA60, 0x0099EAF0, 0x0099EC70, 0x0099EE20, 0x0099F0A0, 0x0099F100, 0x0099F180, 0x0099F400, 0x0099F570, 0x0099F600, 0x0099F690, 0x0099F7A0, 0x0099F9B0, 0x0099FB60, 0x009A08B0: identical |
| Inline destructor of a shared header, pick-any | 0x009A0B00 | 0x00AB7A70: identical |
| Member of a class template, pick-any | 0x009A0550 | 0x0099EB40, 0x0099F2E0, 0x009A07A0: identical |
| Member of a class template as an explicit specialization, strong, as its landed twin 0x009A0300 | 0x009A0390 | none |
| Function template of STLport, pick-any | 0x009E6D10, 0x009E6FA0, 0x009E7590, 0x009E7D30, 0x009E7E40 | 0x009E6FA0: in 0x009E7590, identical; the others none |
| Plain or virtual function of a .cpp file, strong | 0x00546140, 0x0099B070, 0x0099B2A0, 0x0099E500, 0x0099F390, 0x009A0EA0, 0x009A14E0, 0x00AA49D0, 0x00AB7B00 | none |

**Copies.** No landed row outside the kit has a differing copy of a new name; the comparison is comdat_cmp.py in step 6b. No copy in the kit's objects becomes different from its home either.

**Selection changes (step 7d).** NODUPLICATES to ANY:

- Inline functions of a shared header (HOME_CHANGE.tsv, MAY list of home_change.py): 0x009A0B00 `CFontBank::~CFontBank`, which Fable.exe has inline at 0x009A1090 (CStreamingFontBank::~CStreamingFontBank) and at 0x00AB7A70 (CStaticFontBank::~CStaticFontBank); 0x009A07A0 and 0x009A07F0, with the evidence in section 1.
- Template functions and one member of a class template: 0x009A0550, 0x009E6D10, 0x009E6FA0, 0x009E7590 and 0x009E7E40.

**Left.** 0x009EB260 (CConsole::SendMessageToUser) and 0x009EB590, which calls it, follow in the kit C_CONSOLE_1: the first one expands the constructor 0x009EEA10, whose body has to go into the shared header first.

**Checks.** Behaviour tests on the staged kit: 31 PASS (logs/kit_tests.log). Headers: the build preprocessed every source and test that includes one of the three (26,014 files) with the old and the new headers; the text is the same except in 13 rows and one test, all in this kit, and those were compiled and compared. Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Tracker moves.** EXPECTED_MOVES.tsv has 27. Two go down on paper: GetStringExtents 0x009A14E0 and 0x00AB7B00 move from agree_pdb to rtti_identified, because the tracker compares the spelling and `G` is not the PDBs' `_W` (next paragraph). The names themselves are the same.

**Names against the PDBs (pdb_sig_check.py).** Four names of the kit stand in a PDB with another signature.

- `CWideString::FindCharPos` (0x0099B070), `CStreamingFontBank::GetStringExtents` (0x009A14E0) and `CStaticFontBank::GetStringExtents` (0x00AB7B00) differ only by `_W` against `G`: Fable.exe is compiled without native wchar_t (owner's decision, FINDINGS_LOG.md 813 and 815).
- `CPlayerGui::PGuiDef` (0x013B878C, used by 0x00438570) is public in the text, as at HEAD; Ego_d.pdb has it private. The kit leaves it. A later own-names kit changes it together with all its users.

**Not checked.** The game was not run.

**Names this kit helps to close.** 0x0099EBF0 (CCharString(const char*, long)): 0x00438570, 0x00699090, 0x006AC910 and 0x00AA49D0. 0x0099EC30 (CCharString(const CCharString&)): 0x009E6FA0. 0x0099EAE0 (~CCharString): 0x00438570, 0x00546140, 0x00699090 and 0x009A0B00. 0x0099A300 (~CBaseClassNonCopyable): 0x009A0B00. 0x00A01B50 (GetPItem): 0x00699090.

## Landing

- Queue subject: land: 31 rows, string functions, their last callers, a sort family and the font bank take their proper names
- Catalog edits (CATALOG_EDITS.tsv): five Module labels, and the CompilerFlags of 0x0099EB40 in rebuild/build_candidates.ps1, none before, `/O2 /Oy /W3 /d2inlS49` after.
- Body: made-up strings, guards, element types and one wrong class name give way to the shared classes and to the names of the PDBs and of STLport. The function of every row keeps its bytes. fable_string.h, engine/CFontBank.h and engine/CGameCameraManager.h get opt-ins that are off by default; the wide character of engine/CFontBank.h is unsigned short now, as in the rest of the lane, with the same code in every unit that includes it.
