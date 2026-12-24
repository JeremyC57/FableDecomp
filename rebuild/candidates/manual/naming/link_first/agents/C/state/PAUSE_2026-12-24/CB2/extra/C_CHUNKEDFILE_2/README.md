# C_CHUNKEDFILE_2: four mesh chunk classes have their own functions and right class tables

Account C kit (builder CB2): 13 rows, 1 shared header, 8 rows with a new name of their own function (RENAME.tsv has these and the names of the callees). **Built from B's hand-over** (part C of B_CHUNKEDFILE_1; the other rows are C_CHUNKEDFILE_1, and either kit can land first). Every row was compiled and compared again on the newest text. Four rows have another text than in B's patch: C3DMeshFileVerticesChunk is one unit (section 1). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 7e8e3cc1da. It needs no other open kit.

## 1. What changes, and why

**Problem.** The constructors and factories of four mesh chunk classes store class tables, but some of the functions in these tables were landed in helper classes made up in their rows (`..._Methods`, `...Factory`). So a true table was not possible.

**Cure.** Six of these functions get the names that both PDBs give them, as members of their own class. The rows that store the tables then declare the classes as the PDBs have them, in the slot order of Fable.exe.

| Home | Name now | Class table, slot |
|---|---|---|
| 0x00ABEC70 | C3DMeshFileVerticesChunk::GetChunkDescription() const | 0x0129ECF8, 1 |
| 0x00ABD150 | C3DMeshFileVerticesChunk::ReadFromFile | 0x0129ECF8, 7 |
| 0x00AA6A60 | C3DMeshFileXUVTangentChunk::ReadFromFile | 0x0129E3C0, 7 |
| 0x00AAA0C0 | C3DMeshFileDummyObjectChunk::CreateNewInstance() const | 0x0129E5F4, 9 |
| 0x00AC2970 | C3DMeshFilePartitionChunk::ReadFromFile | 0x0129EF4C, 7 |
| 0x00AC2920 | C3DMeshFilePartitionChunk::WriteToFile const | 0x0129EF4C, 8 |

0x00ABC800, 0x00AA5B30 and 0x00AC29C0 are CreateNewInstance() const of their classes, slot 9 of the same tables. 0x00AA5B30 and 0x00AC29C0 stood on factory classes at HEAD.

**Rows (13).** 0x00AA5B30 0x00AA6A60 0x00AA9E10 0x00AAA0C0 0x00ABC780 0x00ABC7B0 0x00ABC800 0x00ABD150 0x00ABEC70 0x00ABEE10 0x00AC2920 0x00AC2970 0x00AC29C0

**Header.** engine/C3DMeshFilePartitionChunk.h: FABLE_RETAIL_C3DMESHFILEPARTITIONCHUNK declares the real class (PDB members, virtual functions in slot order). Users: 0x00AC2920, 0x00AC2970, 0x00AC29C0. Without the switch the text is as at HEAD.

**Rows with more than a name:**

- 0x00ABD150 and 0x00AA6A60 read through CDataInputStream of the shared header and resize a real vector, as retail does. In 0x00ABD150 the vector's erase 0x00A96A90 and _M_fill_insert 0x00A97040 are declared `extern template`, so the object calls them and holds no copies.
- C3DMeshFileVerticesChunk is one unit on the class of its shared header, engine/C3DMeshFileVerticesChunk.h: 0x00ABC780 defines the constructor, the destructor and CreateNewInstance, in the order of Fable.exe. 0x00ABC7B0 (destructor), 0x00ABC800 (CreateNewInstance) and 0x00ABEE10 (deleting destructor) are thin rows that only include it. At HEAD each of the four wrote the class out itself, and constructor and destructor were defined up to three times. Constructor and destructor stay ordinary, strong functions, as in lib_3d_mesh_file_submesh.obj of all three PDBs. C_CHUNKEDFILE_1 does the same with six other chunk classes.
- 0x00AC2970 creates a C3DMeshPartitionElement and gives it to CCountedPointer::Reset 0x00AC38A0.

**A second strong definition goes.** At HEAD 0x00ABEC70 defined CCharString::CCharString(const char*, long) itself, a stand-in, beside the strong home 0x0099EBF0. It is gone. Copies of this constructor in 0x0099F690, 0x0099F9B0, 0x004FE630, 0x005ACEDA and 0x00B05A90 are not changed by this kit.

## 2. Copies, tests, checks

**Copies that differ from retail.** None in the kit's 13 objects (`pk_all.py`, every copy of a function that has a landed row). At HEAD they held four: the deleting destructor 0x00ABEE10 in 0x00ABC780 and 0x00ABC800, the constructor 0x00ABC780 in 0x00ABEE10, and CCharString(const char*, long) in 0x00ABEC70. Only the last one was used.

**Outside copies.** None. Step 6b of the pre-check read the landed objects outside the kit that could hold one of the 12 names that this kit gives or keeps for its own functions: no object defines one.

**Helpers without a home (NOHOME_BOOK.tsv, 2 lines).** The deleting destructors in slot 0 of the class tables 0x0129E3C0 and 0x0129EF4C. Each equals retail at its address, 0x00AA7370 and 0x00AC3960. Those rows are landed under private names. They can take `??_G<class>@@UAEPAXI@Z`, as the note of each line gives it.

**Models that stay in a row.** All are at HEAD already.

| Models | Rows |
|---|---|
| CChunkedFileChunk | 0x00AA5B30 |
| CMatrix3x4 | 0x00AA5B30 0x00AA9E10 0x00AAA0C0 |
| CCharString | 0x00AA5B30 |
| C3DMeshFileChunk, CDataInputStream | 0x00AA5B30 |
| CDataOutputStream | 0x00AA5B30 0x00AA9E10 0x00AAA0C0 |
| C3DMeshFileXUVTangentChunk | 0x00AA5B30 |
| C3DMeshFileHelperPointChunk | 0x00AA9E10 0x00AAA0C0 |
| C3DVector | 0x00AA9E10 |
| CChunkedFileChunkFactory | 0x00AA9E10 0x00AAA0C0 |
| C3DMeshFileDummyObjectChunk | 0x00AA9E10 0x00AAA0C0 |
| C3DMeshPartitionElement | 0x00AC2920 0x00AC2970 |

**Class tables.** Seven of the 13 objects hold class tables, and every slot is right (`vtgate2.py`). At HEAD the same objects had 38 wrong slots.

**Homes that turn pick-any.** None. All 13 rows keep the kind of their function, so no HOME_CHANGE.tsv line and no line of the MAY list is needed.

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 13, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py` on HAND.tsv and SELF_SYMBOLS.tsv): two hits, both callees and both members of std::vector. 0x00A96A90 `erase` of vector<C3DVertex2>: the PDBs have the signature of the STL that the debug build used; retail uses STLport, whose `erase` takes and returns plain pointers. 0x0075C040 `resize` of vector<C3DVector>: the PDBs have the overload with the count alone; 0x0075C040 takes the count and the value, and has that name at HEAD already. Both names stay.
- Build: 13 rows proven, 0 lines left; the tracker moves are as predicted (12). Behaviour tests: 13 PASS (`logs/kit_tests.log`). 0x00ABEC70 has a new test on the real class; all others stay.
- engine/C3DMeshFilePartitionChunk.h: only the three kit rows that set the switch include it, so no other landed row reads the new text.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: four mesh chunk classes have their own functions and right class tables
- Body: 13 rows, built from B's hand-over. Six functions that stood in made-up helper classes get their PDB names as members of C3DMeshFileVerticesChunk, C3DMeshFileXUVTangentChunk, C3DMeshFileDummyObjectChunk and C3DMeshFilePartitionChunk. The rows that store these classes' tables declare the virtual functions as both PDBs have them, so every slot names the right function. C3DMeshFileVerticesChunk is one unit on its shared header.
