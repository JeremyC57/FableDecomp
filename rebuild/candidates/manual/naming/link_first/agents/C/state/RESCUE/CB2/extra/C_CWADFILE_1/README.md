# C_CWADFILE_1: the twenty functions of CWADFile stand in one file, as in retail

Account C kit (builder CB2), 22 rows and additions to `engine/CWADFile.h` and `engine/CDateAndTime.h`. From plan C5, group OTHER (class table 0x0129CF8C). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

## 1. What changes, and why

**Not a plain rename.** Five rows (0x00A39B40, 0x00A39B70, 0x00A39C80, 0x00A39CC0 and the forwarder 0x00A39DC0) had their own model of the class or none, and 0x00A39C10 was a free function on a byte pointer. The class table that 0x00A39B40, 0x00A39B70, 0x00A39C80, 0x00A39D80 and 0x00A39DF0 store was wrong.

**Edit.** The file of 0x00A39B40 is the unit: it holds the functions of CWADFile in the order of their addresses, on the shared headers. The other nineteen rows only include it (Option S, `OPTION_S.tsv`). The destructor is not written, because the compiler makes it (compiler-generated in Ego_r.pdb); its deleting form 0x00A39DF0 comes with the class table.

**Names (5).** All stand in Ego_r.pdb and FableWin.pdb.

| Address | Name now | Name at HEAD |
|---|---|---|
| 0x00A39B40 | `??0CWADFile@@QAE@AAVCWADBank@@@Z` | the same constructor with a `CBankFileAsync*`. The PDBs have three constructors, and the one with one argument takes a `CWADBank&`. Nothing in Fable.exe calls it directly |
| 0x00A39C10 | `?GetPosition@CWADFile@@UBEJXZ` | a free function CWADFile_GetPosition |
| 0x00A39C80 | `?Clone@CWADFile@@UBEPAVCAFile@@XZ` | not const, returned a CWADFile |
| 0x00A39CC0 | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | Open, not virtual |
| 0x00A39DC0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | a C function CWADFile_Open that jumped to `ForwardTarget_00a39cc0` |

**Open and InternalOpen.** Slot 1 of the table (0x0129CF90) holds 0x00A39DC0, so that is the virtual Open; it only jumps to 0x00A39CC0. The constructor 0x00A39D80 calls 0x00A39CC0 at 0x00A39DAE. These are the only two uses of 0x00A39CC0 in Fable.exe, both in this unit, and 0x00A39DC0 stands only in the table. So no row outside the kit has to follow.

**Shared header.** `engine/CWADFile.h` gets `FABLE_RETAIL_CWADFILE_COMPLETE` (off by default): the two missing constructors and the private InternalOpen, declarations only. The six static asserts of the header keep the line number they had (`FABLE_STATIC_ASSERT_AT`), because the number is part of a name in the objects. The text that the compiler sees was compared for all 16 rows that include the header: no row outside the kit changes (0 differing lines).

**The home of CFileInformation's constructor, 0x0099A540, turns from strong to pick-any (HOME_CHANGE.tsv).**

- 0x00A39D20 has a CFileInformation as a local variable, so the compiler writes that class's constructor into the unit's object, and so into the object of every row that includes the unit. The row 0x0099A540 defined the same name as an ordinary function, and the linker takes only one of such a pair.
- The constructor is compiler-made: the type records of Ego_r.pdb and FableWin.pdb say so. The name `??0CFileInformation@@QAE@XZ` stands in one PDB name set, FableWin.pdb (user_profile_manager.obj). It does not change. Fable.exe has it expanded at 0x00A39D2B and 0x0099A5AE, and nothing calls 0x0099A540.
- Retail's copy stands before CDiskFileWin32::GetFileInformation, 0x0099A5A0, which has such a local variable too. The object of that row holds the 28 bytes already. So 0x0099A540 becomes a thin row on that file.
- The body stays written out, as `CFileInformation() { }` in engine/CFileInformation.h, behind a switch that is off by default and that the header has already (FABLE_RETAIL_WAD_ADD_FILE_PASS24). 0x0099A5A0 takes the class from there now. Its own copies of CDateAndTime, CFileInformation and CDiskFileWin32 are gone, and it uses the shared headers. Its function and the set of names in its object stay the same.
- For that, `engine/CDateAndTime.h` gets `FABLE_RETAIL_CDATEANDTIME_INITIALISE_FILETIME` (off by default): the declaration of `Initialise(const _FILETIME&)`, 0x009E9CB0, as both PDBs have it. IPROOF
- Landed objects that define it: 0x00412090, 0x0099A5A0, 0x00A39D20 and 0x00A3A410. Each copy has the 28 bytes and the three calls of the home (`comdat_cmp.py`); only the selection differed.

**COMDAT selection of the other rows.** SELECTION

**Copies outside the kit.** STRONGDEF

**Tests.** Four tests change with the names: 0x00A39C10, 0x00A39C80, 0x00A39CC0, 0x00A39DC0. Their old versions tested a copy of the function that stood in the test (0x00A39DC0 tested nothing); now they are linked against the built functions. The cases are the same; for InternalOpen that is a name with text and one without, each with the checksum it must give, and the position goes back to 0.

**Changed comments.** The thin rows say what the function does and where its code stands. What the old headers said about the code's shape went into the unit where it still holds.

## 2. Checks

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 22.
- Copies that differ from their landed row: HEADNEQ
- Class tables: VTAB
- Names against the PDBs' signatures (`pdb_sig_check.py`): SIGS
- Local classes (`local_models.py`): LOCAL
- Build and behaviour tests: BUILT
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the functions of CWADFile share one unit and store retail's class table
- Body: 22 rows. The file of 0x00A39B40 holds the class on the shared headers and nineteen rows include it. Five functions get their PDB names: the constructor takes a CWADBank, 0x00A39CC0 is InternalOpen, and 0x00A39DC0 is the virtual Open that calls it. The class table 0x0129CF8C is right in every row that stores it. The compiler-made constructor of CFileInformation, 0x0099A540, turns pick-any and comes from the file of 0x0099A5A0. The additions to engine/CWADFile.h and engine/CDateAndTime.h are off by default.
