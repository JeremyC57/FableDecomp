# C_CWADFILE_1: the twenty functions of CWADFile stand in one file, as in retail

Account C kit (second builder machine): 22 rows and additions to `engine/CWADFile.h` and `engine/CDateAndTime.h`. Class table 0x0129CF8C. The source of the unit, the headers and the names are builder CB2's draft of 2026-12-24 for this kit, carried over to the present tree; the tests are new. Built with `respell_batch.py prep / build` at 70f2076585, gated at bc115f6703.

**On top: what needs reading**

- **One home goes from strong to pick-any (`HOME_CHANGE.tsv`): 0x0099A540, the constructor of `CFileInformation`.** The class records of Ego_r.pdb and FableWin.pdb mark it as compiler-generated. Fable.exe has it expanded at 0x00A39D2B and 0x0099A5AE, and nothing calls 0x0099A540.
- **Twenty thin rows (`OPTION_S.tsv`), all but 0x00A39DF0 new.** Nineteen include the file of 0x00A39B40, and 0x0099A540 includes the file of 0x0099A5A0.
- **0x00A39CC0 is `InternalOpen`, not `Open`.** Slot 1 of the class table (0x0129CF90) holds 0x00A39DC0, so that is the virtual `Open`; it only jumps to 0x00A39CC0. The constructor 0x00A39D80 calls 0x00A39CC0 at 0x00A39DAE. These are the only two uses of 0x00A39CC0 in Fable.exe.
- **`engine/CDateAndTime.h` is read by many rows.** With the switches off, 4,256 rows can reach one of the two headers; none of them changes.

## 1. What changes, and why

**Problem.** Five rows (0x00A39B40, 0x00A39B70, 0x00A39C80, 0x00A39CC0 and 0x00A39DC0) had their own model of the class or none, and 0x00A39C10 was a free function on a byte pointer. The class table in the objects of 0x00A39B40, 0x00A39B70, 0x00A39C80, 0x00A39D80 and 0x00A39DF0 had 2 slots instead of 16, and `Clone` stood in the place of `Open`. A link may take such a table for the right one.

**Change.** The file of 0x00A39B40 is the unit: it holds the functions of `CWADFile` in the order of their addresses, on the shared headers. The other rows of the class include it. The destructor is not written, because the compiler makes it (compiler-generated in Ego_r.pdb); its deleting form 0x00A39DF0 comes with the class table.

**Names.** All stand in Ego_r.pdb and FableWin.pdb.

| Address | Name now | Name at HEAD |
|---|---|---|
| 0x00A39B40 | `??0CWADFile@@QAE@AAVCWADBank@@@Z` | the same constructor with a `CBankFileAsync*`. Nothing in Fable.exe calls it |
| 0x00A39C10 | `?GetPosition@CWADFile@@UBEJXZ` | a free function `CWADFile_GetPosition` |
| 0x00A39C80 | `?Clone@CWADFile@@UBEPAVCAFile@@XZ` | not const, returned a `CWADFile` |
| 0x00A39CC0 | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | `Open`, not virtual |
| 0x00A39D80 | `??0CWADFile@@QAE@AAVCWADBank@@ABVCWideString@@W4FileAccessType@@K@Z` | the same constructor with a `CBankFileAsync*` |
| 0x00A39DC0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | a C function `CWADFile_Open` that jumped to `ForwardTarget_00a39cc0` |

No landed row outside the kit uses one of the old names.

**The constructor of `CFileInformation`.**

- 0x00A39D20 has a `CFileInformation` as a local variable, so the compiler writes that class's constructor into the object of the unit, and so into the object of every row that includes the unit. The row 0x0099A540 defined the same name as a strong function, and the linker takes only one of such a pair.
- Retail's copy stands before `CDiskFileWin32::GetFileInformation`, 0x0099A5A0, which has such a local variable too. So 0x0099A540 is a thin row on that file now.
- The body stays written out, as `CFileInformation() { }` in `engine/CFileInformation.h`, behind a switch that the header has already and that is off by default (`FABLE_RETAIL_WAD_ADD_FILE_PASS24`). 0x0099A5A0 takes the class from there. Its own copies of `CDateAndTime`, `CFileInformation` and `CDiskFileWin32` are gone.
- The name `??0CFileInformation@@QAE@XZ` stands in FableWin.pdb (`user_profile_manager.obj`) and Ego_d.pdb, not in Ego_r.pdb. It does not change.

**Shared headers, each by one switch that is off by default.**

- `CWADFile.h`, `FABLE_RETAIL_CWADFILE_COMPLETE`: the two missing constructors and the private `InternalOpen`. Declarations only. The six size checks have their line numbers pinned, so that nothing changes for readers.
- `CDateAndTime.h`, `FABLE_RETAIL_CDATEANDTIME_INITIALISE_FILETIME`: the declaration of `Initialise(const _FILETIME&)`, 0x009E9CB0, as both PDBs have it.

**Records.** `ORACLE_EDITS.tsv`: the name of 0x00A39CC0.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 22 OK.
- Copies: `stagecheck.sh`, which reads every copy in an object against its home in Fable.exe, found none that differs, used or unused; `usedcopies.py` found none either.
- Header readers with the switches off: 4,256 rows can reach one of the two headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 70f2076585: pre-check PASS; step 4: 33 of 33 rows; step 4c: 41 references, 0 BAD; step 4d: 22 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 22 rows, 0 not PASS. Each of the 22 rows has a new test that links the row's own object.
  - The test of the class builds a file by each of its constructors and calls every other function through the class table: a name with text and one without, reading, moving, the path, the information record, a copy.
  - The test of 0x0099A5A0 uses a real file: three times and the read-only attribute, a file that can be written, and no file at all.
  - 20 deliberate errors, each in a copy of a row: all 20 tests failed. 0x00A39DF0 and 0x0099A540 (made by the compiler, or empty) have none.
  - The callees are stand-ins, but for the Windows functions, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

19 in 19 rows. The bytes of the copy equal Fable.exe. The name that it calls is defined in the same file: `InternalOpen` stands in the unit that all 19 rows include. The column "Fable.exe calls" has the name of HEAD; this kit gives the home 0x00A39CC0 the name that the copy calls.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00A39B40 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39B70 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39BA0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39BB0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39BE0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39BF0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C00 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C10 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C20 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C30 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C40 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C70 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39C80 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39CC0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39D20 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39D80 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39DD0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39DE0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |
| 0x00A39DF0 | `?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z` | `?InternalOpen@CWADFile@@AAEXABVCWideString@@W4FileAccessType@@K@Z` | 0x00A39CC0 `?Open@CWADFile@@QAEXABVCWideString@@W4FileAccessType@@K@Z` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the functions of CWADFile share one file and store the whole class table (C_CWADFILE_1)`
- Body: `22 rows. The file of 0x00A39B40 holds the class on the shared headers and nineteen rows include it. Five of its rows had a class table of two slots with a wrong function; it has all sixteen now. 0x00A39CC0 is InternalOpen, and 0x00A39DC0 is the virtual Open that calls it. The compiler-made constructor of CFileInformation comes from the file of its first user. No row's own function changes a byte.`
