# C_GRAPHBANK_1: texture, graphic, mesh and lip-sync banks with their whole class tables (12 tables)

Account C kit (second builder machine): graphic and mesh banks from the list of wrong class tables, and two leftovers of C_ANIMPHYS_1. 36 rows, 9 changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at 4b37a93047, gated at 0c7aad990f.

**On top: what needs reading**

- **New in version 2: 0x00A696D0, `CTextureManager::Uninitialise`, is in the kit as a thin row of 0x00A6A360.** In version 1 the header had this function under `private:` and the file wrote it inline, so five objects had a copy under the name `?Uninitialise@CTextureManager@@AAEXXZ`; the home and all three PDBs have the public `QAEXXZ`. Now the function is public in the header and is written in the file before 0x00A69980, in Fable.exe's order, without `inline`. The row stays strong. Its local class `CTextureManager` is gone.
- **Two objects called a destructor that no landed row defines, and Fable.exe has no address for it:** 0x00A42980 (`~CLipSyncDataBankEntry::CData`) and 0x00A6A330 (`~CPreallocTexturePool`). The calls stood in their copies of a deleting destructor. A link would miss both names. The class records mark these destructors as the compiler's, so the classes declare none now, and the deleting destructors 0x00A437B0 and 0x00A6BFC0 expand them, as in Fable.exe.
- **Six homes go from strong to pick-any: 0x00A43580, 0x00A2CFA0 and 0x00A2CFE0 (`HOME_CHANGE.tsv`), and the deleting destructors 0x00A01800, 0x00A437B0 and 0x00AA4A20.**
  - 0x00A43580, the constructor of `CLipSyncDataBankEntry::CData`, is written in the class. In FableWin.pdb's `lib_lipsync_data_bank.obj` it is function 47: `BeginLoading`, its first user, is 45, `CLipSyncDataBank::GetResourceBank`, another function that stands in its class, is 46, and the compiler-made deleting destructor and destructor of `CData` are 48 and 49; `CData::BuildLipSync`, which is written in the file, is 51. Ego_r.pdb has no copy, because `BeginLoading` expands it there. Fable.exe expands it in 0x00A42980, and a scan finds no call of 0x00A43580 and no pointer to it.
  - 0x00A2CFA0 and 0x00A2CFE0, constructor and destructor of `CMeshBankStateBlock::CLODStateBlock`, are written by the compiler: the class records of Ego_r.pdb and FableWin.pdb mark them so. Fable.exe expands the constructor in 0x00A2D650 and never calls 0x00A2CFA0. It calls the destructor at 0x00A2D757.
  - The three deleting destructors were functions written by hand; now they come with the class tables.
- **26 thin rows (`OPTION_S.tsv`), 22 of them new.** 0x00A2D770 and 0x00A2E370 keep their text, but for one comment line in 0x00A2E370 (`// Flags:`, next point); their objects change with the parent. 0x00A6B590 and 0x00A6C000 were thin rows before and stand on 0x00A6A360 now.
- **`/Gr` for five files and their thin rows (`CATALOG_EDITS.tsv`), 22 rows; the build writes the flags into each of them as a comment `// Flags:`.** Fable.exe calls STLport's helpers in these files with arguments in ecx and edx; STLport gives these functions no calling convention. One call for each file:

| File | Call in Fable.exe | edx loaded at | ecx loaded at | Called |
|---|---|---|---|---|
| 0x009FEA20 | 0x00A00EE9, in `erase` of the list of frames | 0x00A00EDA | 0x00A00EE5 | 0x00A00B20 |
| 0x009FF8B0 | 0x00A0130A, in `_M_fill_insert` of the list of graphics | 0x00A01306 | 0x00A01308 | 0x009FFEB0 |
| 0x00A016F0 | 0x00A00FCD, in `_M_fill_insert` of the list of frames | 0x00A00FC9 | 0x00A00FCB | 0x00A00750 |
| 0x00A27350 | 0x00A274C3, in the row itself | 0x00A274B2 | 0x00A274BD | 0x00A2BD20 |
| 0x00A6A360 | 0x00A6BFCE, in the deleting destructor 0x00A6BFC0 | 0x00A6BFC3 | 0x00A6BFC6 | 0x00A6B700 |

- **One copy of a function from elsewhere is cured, though no row's own code uses it:** the destructor of `CArray<CArray<C2DLineF> >`, 0x00A73AE0, in 0x00A6DA40's object, by a switch of `stlport/fable_containers.h` that its home uses too. The home stands behind the row in the link order, so a link would have taken the row's copy.
- **Two copies in 0x00A2D650's object differ from their homes, and nothing refers to them:** STLport's constructors of the tree of `map<CCharString, long>`, 0x00430022 and 0x0043019F. The homes are compiled for size, the copies for speed. The homes stand on lines 1088 and 1093 of `link_order.txt`, the row far behind them on line 34699, so a link takes the homes. In the emulator each copy does the same as its home: 60 runs, every block run, every deliberate mistake found (`DIFFCOPY_OK.txt`, `logs/control`). The thin rows 0x00A2CFA0, 0x00A2CFE0 and 0x00A2D770 have the same object and their own entries. The cures tried are at the end of part 2.
- **0x00A016F0 defines `CGraphicInfoFrame`'s default constructor 0x009FDB80 in the same file,** as Fable.exe's lib_graphic_data_bank does: Ego_r.pdb and Fable.exe have it among the functions of that file, and `resize` expands it.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one or two of the virtual functions, or invented some. The compiler then writes a class table that is too short or has a wrong function, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all twelve.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows whose object had it wrong | Slots |
|---|---|---|---|
| 0x0122F84C | `CSurface` | 0x00B2C4E0 | 1 |
| 0x0129C82C | `CBankStateBlock` | 0x009FEBC0, 0x00A013D0, 0x00A2D650, 0x00A2D770 | 4 |
| 0x0129C878 | `CGraphicInfoFrame` | 0x00A016F0 | 1 |
| 0x0129C888 | `CGraphicBankStateBlock` | 0x009FEA20, 0x00B2C4E0 | 4 |
| 0x0129C8CC | `CGraphicDataBank` | 0x009FEA20, 0x009FEBC0, 0x00A013D0 | 26 |
| 0x0129C938 | `CGraphicDataBank`, the part of `CResourceBank` | none; it comes with the constructor | 1 |
| 0x0129CE7C | `CMeshBankStateBlock` | 0x00A2D650, 0x00A2D770 | 4 |
| 0x0129CE94 | `CMeshDataBank` | 0x00A27350, 0x00A2E370 | 22 |
| 0x0129D3A4 | `CLipSyncDataBankEntry::CData` | 0x00A42980, 0x00A43580 | 10 |
| 0x0129DC24 | `CManagedTextureData` | 0x00A69980, 0x00A6A540, 0x00A6B590, 0x00A6B5B0 | 10 |
| 0x0129DC50 | `CPreallocTexturePool` | 0x00A6A330, 0x00A6A360, 0x00A6BFC0 | 2 |
| 0x0129DC5C | `CTextureManager` | 0x00A6A360 | 1 |

- **Files that hold more than one function,** as Fable.exe's code shows (one function expands another of the same file): the texture manager (0x00A6A360, 10 rows), the lip-sync entry (0x00A42980, 5 rows), the graphic bank (0x009FEA20, 6 rows), the frame list (0x00A016F0, 3 rows), the mesh state block (0x00A2D650, 4 rows), `CPhysicsMesh` (0x00A6DA40, 2 rows).
- **Rows that the checks asked for:** 0x009FEB80, 0x009FECE0 and 0x00A013D0 defined a function of the graphic bank a second time as soon as the bank had its real name; 0x009FDB80, 0x00A2CFA0, 0x00A2CFE0 and 0x00A696D0 were homes of functions that these files write.
- **Leftovers of C_ANIMPHYS_1:** 0x00AA4A20 is a thin row of 0x00AA4710 under its real name. 0x00A6DA40 uses `engine/CPhysicsMesh.h` instead of its own copies of the classes and defines the private `CalculateSegmentation`; its row 0x00A6C850 includes the file.
- **Changed headers, each by switches that are off by default:** `CManagedTextureData.h`, `CPreallocTexturePool.h`, `CTextureManager.h`, `CLipSyncDataBankEntry.h`, `CGraphicDataBank.h`, `CGraphicInfo.h`, `CMeshDataBank.h` (every member with its type), `CEngineSurfaceCompositionManager.h`, `CPhysicsMesh.h`. Every added member is in the class records of Ego_r.pdb and FableWin.pdb.
- **Names.** Nine rows get their real names: 0x009FD990, 0x009FF8B0, 0x00A009A0 (public virtual), 0x00A01800, 0x00A42A80, 0x00A42FB0, 0x00A43580, 0x00A437B0 and 0x00AA4A20. All are in all three PDBs, except 0x00A43580 (FableWin.pdb and Ego_d.pdb) and 0x00A2CFA0 (the same two; the name is as at HEAD). No landed row outside the kit uses one of the old names.
- **Comment `// Leaf:`.** Every row whose text changes has it with the full name now; 0x009FF8B0, 0x00A01800, 0x00A42FB0, 0x00A43580, 0x00A437B0, 0x00A696D0, 0x00A69980 and 0x00AA4A20 had none at HEAD; 0x00A009A0, 0x00A42A80 and 0x00A6A360 had a short one.

**Records.** `VT_GONE.tsv`: 0x009FEBC0 and 0x00A013D0 no longer write the table of an invented class `BankState`; they write `CBankStateBlock`'s. `EXPECTED_MOVES.tsv`: 19 lines, two corrected by hand after the build. 0x00A00ED0 goes to agree_descriptive, not agree_std, because its name has a line in `descriptive_names.tsv`. 0x00B2E340 goes to catalog_standin, not agree_pdb: the last false caller spelling is gone, but the catalog's module of that row, which is not in this kit, still reads `CCountedPointer_00b2de90`; its real name is `CCountedPointer<CGraphicBankStateBlock>`.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 34 OK, 2 BETTER. BETTER are 0x009FEBC0 and 0x00A013D0: they no longer write the table of `BankState` (`VT_GONE.tsv`).
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 36 objects, 0 names with another letter.
- Copies: `stagecheck.sh`, which reads every copy in an object against its home in Fable.exe, found two that differ, both unused: 0x00430022 and 0x0043019F in 0x00A2D650's object (see the top). No used copy differs; `usedcopies.py` found none either. The three thin rows of 0x00A2D650 have the same two copies. No landed row writes these two copies with the same bytes (1,266 rows compiled whose text names such a map or uses a header that has one), so there is no `PK_DEBT.tsv`.
- Header readers with the switches off: 1082 rows can reach one of the nine headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 4b37a93047: pre-check PASS; step 4: 43 of 43 rows; step 4c: 172 references, 0 BAD, 4 calls whose name is not that of the home (0x009FEB80, 0x009FEBC0 and 0x009FECE0 call `std::vector<CGraphicInfo>::erase` 0x00A00E60 under its full name, whose copy with equal bytes is in the same object, while the row of 0x00A00E60, outside this kit, has the vector with one argument; 0x00A013D0 jumps to 0x00A01800 as `??_E`, the compiler's other name for `??_G`); step 4d: 36 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 36 rows, 0 not PASS. Each of the 36 rows has a new test that links the row's own object.
  - 0x00A27350 runs with every member filled and with nothing in it; the order of the whole tear-down is read from Fable.exe.
  - 0x00B2C4E0 runs with five sizes: a power of two, sides that are rounded up, below the lower limit, above the upper limit, and with and without alpha.
  - 22 deliberate errors, each in a copy of a row: all 22 tests failed. The rows made by the compiler have none.
  - The two calls of a missing destructor are no behaviour that a test can show: HEAD's objects do not link without that name.
  - The callees are stand-ins, so the tests say nothing about them.

### Harmless copies: cures tried (`DIFFCOPY_REF.tsv`, `DIFFCOPY_OK.txt`)

Cures tried for 0x00A2D650 0x00430022: the constructor declared only: the row calls it and has 101 bytes instead of 98; FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE: the row has 63 bytes; both constructors written out for this map and compiled for size: the row and both copies are equal, but it is library text by hand in a class header for two copies that a link never takes, so it was left out. Nothing in the object refers to the copy.
Cures tried for 0x00A2D650 0x0043019F: this constructor and the one of its base declared only: the row has 63 bytes instead of 98; FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE: the row has 63 bytes; both constructors written out for this map and compiled for size: the row and both copies are equal, but it is library text by hand in a class header for two copies that a link never takes, so it was left out. Nothing in the object refers to the copy.
Cures tried for 0x00A2CFA0 0x00430022: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.
Cures tried for 0x00A2CFA0 0x0043019F: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.
Cures tried for 0x00A2CFE0 0x00430022: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.
Cures tried for 0x00A2CFE0 0x0043019F: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.
Cures tried for 0x00A2D770 0x00430022: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.
Cures tried for 0x00A2D770 0x0043019F: the object is that of 0x00A2D650 (thin row), so the cures tried are the four of 0x00A2D650, and none was taken for the reasons given there. Nothing in the object refers to the copy.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: texture, graphic, mesh and lip-sync banks with their whole class tables (C_GRAPHBANK_1)`
- Body: `36 rows of the texture, graphic, mesh and lip-sync banks had local classes, and the class tables in their objects were short or had invented functions. They use the shared headers now. Two objects no longer call destructors that no row defines. Nine functions get their real names. No row's own function changes a byte.`
