# C_BANKFILE_1: the bank file classes with their whole class tables (13 tables)

Account C kit (second builder machine): the bank file family from the list of wrong class tables. 50 rows, 11 changed headers of `engine/`, no new header. No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at e340949079, gated at b6eed413d8.

**On top: what needs reading**

- **Two destructors move into the file of their constructor and stay strong:** `~CShaderDataBank` 0x00A620D0 (file of 0x00A62020) and `~CFontDataBank` 0x00A63680 (file of 0x00A63630). The deleting destructors 0x00A62860 and 0x00A63B30 have the destructor expanded in Fable.exe, so constructor and destructor stood in one source file. The destructors and the deleting destructors are thin rows (`OPTION_S.tsv`). Landed rows of the same form: 0x00723F90 with 0x00723FD0, 0x0071A790 with 0x0071A670.
- **Three functions move into the file of a constructor that they have expanded, and stay strong:** `CStreamingFontDataBank::NotifyEntryAdded` 0x00A5F430 (file of `CStreamingFontDataBankEntry`'s constructor 0x00A5F110), `CFontDataBank::NotifyEntryAdded` 0x00A636C0 (0x00A63440) and `CBankFileAsync::GetAsyncEntry` 0x009D58D0 (0x009D5260). With the constructor's text in the header the three rows also had their bytes, but their objects kept a pick-any copy beside the strong home (step 6b, three clashes). In one source file there is one definition, and the constructors stay strong.
- **Four rows go from strong to pick-any:** the deleting destructors 0x0050F070 and 0x009CB840, and two members of class templates, `~_Rb_tree` 0x0057988C and `CCountedPointer<CWADBank>::Reset` 0x0050F2B0. None needs a HOME_CHANGE line (EXTRA_RULES, 2026-12-23).
- **0x0050F2B0 is in the kit for its only caller.** `CWorldMap::SetAsUsingWAD` 0x004FDAB0 drops the bank with `LevelWADBank.Reset(0)`, expanded in two places, and calls the function in a third. With that text the row has Fable.exe's 269 bytes, and its object holds a copy of `Reset`. A strong home beside it would be a second definition, so the home is the header's text now, instantiated.
- **Names that need a word on their source:** `??0CWADBank@@QAE@XZ` (0x0050B420) is in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb. 0x009CB730 is the compiler's own thunk (`??_ECDataBank@NGameText@@WBGE@AEPAXI@Z`, already its name at HEAD) and in no PDB. The name of 0x0057988C is STLport's: the destructor of the tree of `map<CCharString, unsigned long>`, the type that its callers bind. No PDB has it, because the PDB builds use another STL (`DESCRIPTIVE.tsv`). Every other own name is in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
- **`engine/CDateAndTime.h` and `engine/CResourceList.h` change although thousands of rows can reach them.** A member function can only be declared in its class. 0x009CB710 and 0x00A5F9D0 call the constructor of `CDateAndTime` with seven values; 0x009C85A0 expands `CResourceList::SetResourceUnloadDelay` (FableWin.pdb and Ego_d.pdb), which writes a private member. It is one function each, behind a switch that is off by default.

## 1. What changes, and why

**Problem.** The rows of these classes had local classes with one to six virtual functions, so their objects stored class tables that are too short, some with placeholder names. VC7.1 marks a table as pick-any: a link may take the short one, and every object of the class would then call past its end.

**Change.** The rows use the shared headers. Each class has its virtual functions, constructor, destructor and members as the PDBs have them. Where a PDB class overrides a function and the slot in Fable.exe holds the function of the base class, the header follows Fable.exe: `CShaderDataBank` has no `AddEntryMultipleFiles` and no `GetEnumerationType` of its own.

- **Changed headers, the whole class behind a switch:** `CShaderDataBank`, `CFontDataBank`, `CStreamingFontDataBank`, `CFontDataBankEntry`, `CStreamingFontDataBankEntry`, `NGameText_CDataBank`.
- **Changed headers, single functions or member types behind a switch:** `CBankFile` (constructor, `EntrySetUpdate`, the types of five members, the bodies of the symbol tree's functions compiled for size), `CPackedUIntArray` (constructor, destructor), `CBankFileAsyncEntry` (body of the empty destructor), `CResourceList`, `CDateAndTime`.
- **20 rows get their real name:** 0x0050B450, 0x0050F070, 0x0057988C, 0x009C79D0, 0x009C8BF0, 0x009CB710, 0x009CB840, 0x009CC300, 0x009CC9F0, 0x00A5EE90, 0x00A5EEA0, 0x00A5F110, 0x00A5F9C0, 0x00A5F9D0, 0x00A62000, 0x00A62980, 0x00A63340, 0x00A63420, 0x00A63440, 0x00A63AC0. No landed row outside the kit uses one of the old names.
- **`CWADBank` declares neither constructor nor destructor:** Ego_r.pdb and FableWin.pdb mark both as compiler-generated. The row 0x0050B420 keeps the helper that makes its object emit the constructor, and stays pick-any.
- **Used copies that differed at HEAD and are gone:** the deleting destructor of `CFontDataBank` in 0x00A63630, that of `CStreamingFontDataBankEntry` in 0x00A5F430, that of `CBankFileAsyncEntry` in 0x009D5260, `~CBankFile` in 0x009CD480.

**Class tables.** Each is wrong in HEAD's object and right in the kit's (slots written, in the object of the row that stores the table):

| Table | Class | Rows | Slots in Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0129B54C | `CBankFile` | 0x009CD480, 0x009CE180, 0x009D47A0 | 20 | 1, 6, 20 (slot 16 with a wrong name) | 20, all right |
| 0x0129B8D4 | `CBankFileAsync` | 0x009D5F80, 0x009D6490, 0x009D81A0 | 20 | 1, 1, 20 (slot 16 with a wrong name) | 20, all right |
| 0x0129B880 | `CBankFileAsyncEntry` | 0x009D5260, 0x009D58D0, 0x009D6FA0 | 1 | 1 (its function differed), 4, 1 (right) | 1, all right |
| 0x0129B4D4 | `NGameText::CDataBank (CBankFileAsync part)` | 0x009C85A0, 0x009C87C0, 0x009CB730, 0x009CB840 | 20 | 1, 1, 1, none | 20, all right |
| 0x012442DC | `CWADBank` | 0x004FDAB0, 0x00502170, 0x0050B420, 0x0050F070 | 20 | 4, 2, 1, none | 20, all right |
| 0x0129D5CC | `CStreamingFontDataBank` | 0x00A5F290, 0x00A5F3A0, 0x00A5FA30 | 20 | 1, 1, 1 | 20, all right |
| 0x0129D5B4 | `CStreamingFontDataBankEntry` | 0x00A5F110, 0x00A5F430, 0x00A5F800 | 4 | 1, 2, 1 | 4, all right |
| 0x0129D644 | `CShaderDataBank` | 0x00A62020, 0x00A620D0, 0x00A62860 | 20 | 1, 1, 1 | 20, all right |
| 0x0129D630 | `CShaderBankStateBlock` | 0x00A62020, 0x00A620D0, 0x00A62860 | 4 | 1, none, none | 4, all right |
| 0x0129DA84 | `CFontDataBank` | 0x00A63630, 0x00A63680, 0x00A63B30 | 20 | 1, 1, 1 | 20, all right |
| 0x0129DA70 | `CFontDataBankEntry` | 0x00A63440, 0x00A636C0, 0x00A63970 | 4 | 1, 1, 1 | 4, all right |
| 0x0129C82C | `CBankStateBlock` | 0x009FCCA0, 0x00A620D0, 0x00A62860, 0x00A63B30 | 4 | 1, 1, 1, 1 | 4, all right |
| 0x012A1EE4 | `CStaticMapBankFile` | 0x00B3ECC0, 0x00B423F0 (not in the kit) | 20 | 20 (slot 16 with a wrong name) | 20, all right |

**Rows outside the kit that still store one of these tables too short:** 0x00A2D650 and 0x009FEBC0 (`CBankStateBlock` 0x0129C82C); a later kit of C (graphic and mesh banks) takes them. `CParticleDataBank` (0x0129F38C) belongs to C_PSCTAB_1.

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv`, `ORACLE_EDITS.tsv`: the name of 0x0057988C; the other renamed rows had their name there. `EXPECTED_MOVES.tsv`: 25 lines, one corrected by hand after the build. The build predicted `agree_std` for 0x0057988C, because it does not read `DESCRIPTIVE.tsv`; with that file's line the tracker gives `agree_descriptive` (the first pre-check stopped there), and the line says so now. `VT_GONE.tsv`: 0x00A62860 no longer stores the table of `CBankFile` (0x009CD480 does); 0x009C87C0 and 0x009CB730 store the second table of `NGameText::CDataBank` under the name of its real base class.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 47 OK, 3 BETTER.
- Header readers with the switches off: 5,743 rows can reach one of the 11 headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` in the asserts included (line markers left out). They were not compiled.
- Checks before the gate, with the kit applied at e340949079: pre-check PASS; step 4: 53 of 53 rows; step 4c: 244 references, 0 BAD, 2 calls whose name is not that of the home (named in the next lines); step 4d: 50 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- The two calls that step 4c counts as stand-in: 0x00502170 (section 3), and the thunk 0x009CB730, whose object calls the home 0x009CB840 as `??_ECDataBank@NGameText@@UAEPAXI@Z`, the compiler's other name of the deleting destructor.
- Behaviour tests, `logs/kit_tests.log`: 50 rows, 0 not PASS. 49 rows have a new test, 0x0050F2B0 keeps its landed one; every test links the row's own object and does not link without it.
  - Constructors and destructors: the calls in their order, taken from a run of Fable.exe's own code in an emulator (0x009D5F80 and 0x009D6490 were read by hand, because they call Windows); the members that are written; every function of the class table by its slot; the deleting destructor with and without the free.
  - The other rows: values and calls read from the code of Fable.exe, with the empty and the refused cases.
  - 14 deliberate errors, each in a copy of a row: all 14 tests failed.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked, and left out

- The order of functions in a linked image.
- **0x00502170 has a fault that stands at HEAD too:** it calls its own stand-in `GetLevelFilesFromWorldFile` instead of 0x00501D30. The stand-in does not read the world file, so a linked program would behave differently there. This is no harmless copy, and `DIFFCOPY_OK.txt` has no line for it. Likely cure for a later kit: both functions in one source file, with the real body of 0x00501D30 (Fable.exe has one call, at 0x005021AF).

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?GetLevelFilesFromWorldFile@CWorldMap@@QAEXABVCWideString@@AAU?$vector@VCWideString@@@@@Z` | 0x00501D30 | 1: 0x00502170 | 0x00502170 |

## Landing
- Queue subject: `land: the bank file classes with their whole class tables (C_BANKFILE_1)`
- Body: `The rows of the bank files, font banks, shader banks, text bank and level bank had local classes, and the class tables in their objects were too short. They use the shared headers now, with the virtual functions that the PDBs have. 20 functions get their real names. No row's own function changes a byte; every table was read against Fable.exe.`
