# C_STREAMTAB_1: the data streams and the zlib compressor write whole class tables, 41 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

41 rows. 8 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_STREAMTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x009945B0 | `int CMemoryDataOutputStream_GetPosition(unsigned char const *)` | `unsigned long CMemoryDataOutputStream::GetPosition(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00994C80 | `CCharString CDataInputStreamReader::ReadNullTerminatedString(void)` | `CCharString CDataInputStream::ReadNullTerminatedString(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00996990 | `CCompressedMemoryDataInputStream_Retail::CCompressedMemoryDataInputStream_Retail(void c...` | `CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream(void const *, unsigned long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00996A40 | `void CCompressedMemoryDataInputStream_Retail::OpenMemorySource(void const *, long, long)` | `void CCompressedMemoryDataInputStream::OpenMemorySource(void const *, unsigned long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00996D80 | `CNamedDataStream::~CNamedDataStream(void)` | `CDataOutputStream::~CDataOutputStream(void)` | FableWin.pdb, Ego_d.pdb |
| 0x009C7060 | `CCompressorZlib_Retail::CCompressorZlib_Retail(CCompressorZlib_Retail const &)` | `CCompressorZlib::CCompressorZlib(CCompressorZlib const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A3A7F0 | `unsigned long CCompressorZlib_Retail::CompressStream(void *, unsigned long)` | `unsigned long CCompressorZlib::CompressStream(void *, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A3A8C0 | `unsigned long CCompressorZlib_Retail::FinishCompressStream(void *, unsigned long, bool *)` | `unsigned long CCompressorZlib::FinishCompressStream(void *, unsigned long, bool &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x005290E0 | `std::vector<unsigned char>::vector<unsigned char>(std::vector<unsigned char> const &)` | 0x009C7060 |
| 0x00A3A7D0 | `unsigned long CCompressorZlib::GetRequiredWorkspaceSize(void)` | 0x009967E0, 0x00996A40 |
| 0x01245974 | `const CCompressorZlib::`vftable'` | 0x009C7060 |
| 0x0129A758 | `const CCompressedMemoryDataInputStream::`vftable'` | 0x00996990 |
| 0x0129B424 | `const CACompressor::`vftable'` | 0x009C7060 |

**Not a plain rename.** The rows had local copies of the stream classes and of the compressor, with one virtual function or with others than Fable.exe has in the slots. Some stood on made-up classes (`CNamedDataStream`, `CDataInputStreamReader`, `CCompressorZlib_Retail`, `CCompressedMemoryDataInputStream_Retail`). A call through a missing slot would read the bytes behind the table. The kit has 41 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231710 | `CBaseClass` | 1 | - | - | 1 | 0 | 0x009C7060 |
| 0x01245974 | `CCompressorZlib` | 8 | 1 | 0 | 8 | 0 | 37 rows |
| 0x0129A69C | `CDataStream` | 4 | 1, 4 | 0 | 4 | 0 | 31 rows |
| 0x0129A6B0 | `CDataInputStream` | 11 | 1, 11 | 0, 1 | 11 | 0 | 31 rows |
| 0x0129A6E0 | `CDataOutputStream` | 5 | 1, 5 | 0, 1 | 5 | 0 | 31 rows |
| 0x0129A6F8 | `CFileDataOutputStream` | 5 | 1, 5 | 0, 1 | 5 | 0 | 31 rows |
| 0x0129A710 | `CBufferedFileDataOutputStream` | 5 | 5 | 0 | 5 | 0 | 31 rows |
| 0x0129A728 | `CFileDataInputStream` | 11 | 2, 11 | 0, 1 | 11 | 0 | 31 rows |
| 0x0129A758 | `CCompressedMemoryDataInputStream` | 11 | 11 | 0 | 11 | 0 | 31 rows |
| 0x0129A788 | `CMemoryDataOutputStream` | 5 | 5 | 0 | 5 | 0 | 31 rows |
| 0x0129B424 | `CACompressor` | 5 | - | - | 5 | 0 | 0x009C7060 |

**Renamed homes.** 8 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00994C80 | `?ReadNullTerminatedString@CDataInputStreamReader@@QAE?AVCCharString@@XZ` | `?ReadNullTerminatedString@CDataInputStream@@UAE?AVCCharString@@XZ` |
| 0x00996990 | `??0CCompressedMemoryDataInputStream_Retail@@QAE@PBXJJ@Z` | `??0CCompressedMemoryDataInputStream@@QAE@PBXKJ@Z` |
| 0x00996A40 | `?OpenMemorySource@CCompressedMemoryDataInputStream_Retail@@QAEXPBXJJ@Z` | `?OpenMemorySource@CCompressedMemoryDataInputStream@@QAEXPBXKJ@Z` |
| 0x00996D80 | `??1CNamedDataStream@@UAE@XZ` | `??1CDataOutputStream@@UAE@XZ` |
| 0x009C7060 | `??0CCompressorZlib_Retail@@QAE@ABU0@@Z` | `??0CCompressorZlib@@QAE@ABV0@@Z` |
| 0x00A3A7F0 | `?CompressStream@CCompressorZlib_Retail@@QAEKPAXK@Z` | `?CompressStream@CCompressorZlib@@QAEKPAXK@Z` |
| 0x00A3A8C0 | `?FinishCompressStream@CCompressorZlib_Retail@@QAEKPAXKPA_N@Z` | `?FinishCompressStream@CCompressorZlib@@QAEKPAXKAA_N@Z` |
| 0x009945B0 | `?CMemoryDataOutputStream_GetPosition@@YIHPBE@Z` | `?GetPosition@CMemoryDataOutputStream@@UBEKXZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0052ADA0 | CACompressor CCompressorZlib | none |
| 0x00993EB0 | CDataOutputStream | none |
| 0x00994400 | CBaseClassNonCopyable CCharString CDataOutputStream CFileDataOutputStream | none |
| 0x00994430 | CBaseClassNonCopyable CCharString CDataOutputStream CDataStream CFileDataOutputStream | none |
| 0x00994700 | CAFile CBaseClassNonCopyable CDataInputStream CFileDataInputStream | none |
| 0x00994780 | CDataInputStream CDataStream CFileDataInputStream | none |
| 0x00994B40 | CArray CDataOutputStream CMemoryDataOutputStream | none |
| 0x00994C80 | CCharString CDataInputStreamReader | none |
| 0x009967E0 | CACompressor CCompressorZlib CDataOutputStream | none |
| 0x00996990 | CACompressor CBaseClassNonCopyable CCompressedMemoryDataInputStream_Retail CCompressorZlib CDataInputStream CScopedPointer | none |
| 0x00996A40 | CACompressor CBaseClassNonCopyable CCompressedMemoryDataInputStream_Retail CCompressorZlib CDataInputStream CScopedPointer | none |
| 0x00996D80 | CBaseClassNonCopyable CCharString CDataStream CNamedDataStream | none |
| 0x00996F30 | CBaseClassNonCopyable CCharString CDataStream CFileDataOutputStream | none |
| 0x009971A0 | CBaseClassNonCopyable CDataStream CFileDataInputStream | none |
| 0x009C7060 | CACompressor_Retail CCompressorZlib_Retail CRetailVector z_stream_s | none |
| 0x00A3A7F0 | CCompressorZlib_Retail z_stream_s | none |
| 0x00A3A8C0 | CCompressorZlib_Retail z_stream_s | none |
| 0x00A3ACC0 | CACompressor CCompressorZlib _STLP_alloc_proxy _Vector_base allocator vector z_stream_s | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCompressedMemoryDataInputStream.h | FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE | the declarations of the constructor 0x00996990 and of `OpenMemorySource` 0x00996A40 | 0x00993B50 |
| engine/CCompressorZlib.h | FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT | the declarations of `CompressStream`, both `FinishCompressStream` and `SetupStream` | 0x009967E0 0x00A3A7F0 0x00A3A8C0 0x00A3ACC0 |
| engine/CDataInputStream.h | FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM | the declaration of `OpenStream` (Ego_r.pdb, FableWin.pdb) | 0x00993B50 |

**One source file.** The functions of lib_data_stream.cpp that build and destroy the streams are written in the file of 0x00993B50, which held a part of them already; the others become thin rows of it. The order follows the procedures of lib_data_stream.obj in Ego_r.pdb.

**0x00996D80 is `CDataOutputStream::~CDataOutputStream`.** It destroys the `CCharString NewLine` at +4, stores the table 0x0129A69C of `CDataStream` and goes on to `~CBaseClassNonCopyable` 0x0099A300. The name `??1CDataOutputStream@@UAE@XZ` stands in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb; both PDBs mark it as written by the compiler. The row had the made-up class `CNamedDataStream`. The head comment of 0x00993B50 said that Fable.exe keeps no such function; it is corrected.

**0x00996990 and 0x00996A40** are the constructor and `OpenMemorySource` of `CCompressedMemoryDataInputStream` with `(const void*, unsigned long, long)` in Ego_r.pdb and FableWin.pdb; the rows had `(const void*, long, long)` of a made-up class.

**0x00994C80 is slot 6 of the table of `CDataInputStream`** (0x0129A6B0), `ReadNullTerminatedString`, virtual and public in the PDBs. The row had it as a member of the made-up class `CDataInputStreamReader`.

**0x009945B0 `GetPosition` is slot 2 of the table of `CMemoryDataOutputStream`** (0x0129A788). The row had it as a free function `CMemoryDataOutputStream_GetPosition`; both PDBs have it as a public virtual member.

**0x009967E0 `WriteZlibCompressed`** uses engine/CDataOutputStream.h and engine/CCompressorZlib.h. It expands `WriteSLONG` 0x00993EB0 twice, a function of the same source file. The body stands in this file as an ordinary function, and 0x00993EB0 is a thin row of it; the home stays strong. At HEAD the row had a local stream class with a function `WriteLong` that is in no PDB.

**The compressor.** 0x00A3A7F0 `CompressStream` and 0x00A3A8C0 `FinishCompressStream(void*, unsigned long, bool&)` lose the made-up class; `SetupStream`, private in the PDBs, is expanded in the destructor 0x00A3ACC0. The copy constructor 0x009C7060 is written by the compiler; the row has a small helper of ours that makes the compiler write it.

**Rows that join without a change of their own.** They are landed thin rows; their compiled text changes because the file that they include changes. Their own text, names and tests stay.

| Rows | Joined through the text of |
|---|---|
| 0x0052AE40 | 0x0052ADA0 |
| 0x00405FA0 0x00993AF0 0x00993B10 0x00993B20 0x00993E00 0x00993E50 0x009944A0 0x00995DC0 0x00995DF0 0x00995E70 0x00996AF0 0x00996B30 0x00996BE0 0x00996EA0 0x00996ED0 0x00996F00 0x009971E0 0x00997240 0x009973C0 | 0x00993B50 |

**Two homes become pick-any because the compiler wrote them.** The four conditions of EXTRA_RULES 2026-12-19 (extended to copy constructors on 2026-12-22), one by one:

| Condition | 0x00996D80 `~CDataOutputStream` | 0x009C7060 copy constructor of `CCompressorZlib` |
|---|---|---|
| flag in the class record | compiler-generated in Ego_r.pdb and FableWin.pdb | compiler-generated in Ego_r.pdb and FableWin.pdb; the argument of that record is `const CCompressorZlib&`, the other two constructors are written |
| code in Fable.exe | no store of the own table 0x0129A6E0; the only table stored is 0x0129A69C of the base `CDataStream` at 0x00996D8B, from its expanded destructor | memberwise copy; the tables of the base (0x009C7068) and of the class (0x009C708E) are stored as the compiler does it |
| match | byte-equal, relocations equal | byte-equal, relocations equal |
| name | `??1CDataOutputStream@@UAE@XZ` in FableWin.pdb and Ego_d.pdb | `??0CCompressorZlib@@QAE@ABV0@@Z` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |

**Tests.** Six tests change. What a test checks is not made weaker; all 41 tests were run with the new text and pass.

| Test | Change | Reason |
|---|---|---|
| 0x00405FA0 `CDataInputStream::GetPosition` | stand-ins only (list A); the checks stay | the row includes the file of 0x00993B50, which now calls these functions outside |
| 0x009944A0 constructor of `CBufferedFileDataOutputStream` | stand-ins only (list A); the checks stay | the same |
| 0x009971E0 deleting destructor of `CBufferedFileDataOutputStream` | stand-ins only (list A); the checks stay | the same |
| 0x009945B0 `CMemoryDataOutputStream::GetPosition` | new; includes the row and calls the member on an object with a known value at +0x14 | the old test ran its own copy of the function, not the row |
| 0x00993EB0 `CDataOutputStream::WriteSLONG` | includes the row instead of a class of its own; stand-ins (list B); same value, same expected bytes, still one call of `Write` | the row is a thin row of 0x009967E0, whose file calls the compressor outside |
| 0x009967E0 `CDataOutputStream::WriteZlibCompressed` | includes the row instead of a copy of the function; stand-ins (list B); same three cases and expected values, and a check that the empty case writes nothing | the old test ran its own copy of the text, so it said nothing about the row |

List A, each counts a call that the test does not expect: `CFileDataInputStream::Close`, `InternalReadNextSourceChunk`, `NeedsBufferedRead`, `InternalReadUnbuffered`; `CFileDataOutputStream::SetPosition`, `GetPosition`, `Close`, `Write`; `CCompressorZlib::Compress`, `CompressAsImage`, `Decompress`, `SetStreamInput`, `Initialise`, `GetRequiredWorkspaceSize` and the destructor; `CACompressor::CompressAsImage`, `Compress`, `Decompress`, `SetQuality`, the constructor and the destructor.

List B: `CCompressorZlib::SetStreamInput` 0x00A3AB90, `HasStreamInput` 0x00A3A7E0, `CompressStream` 0x00A3A7F0 and `FinishCompressStream` 0x00A3A8C0 stand for a compressor that copies its input in chunks and ends with two bytes `Z`; `Initialise` resets it. `CArray<unsigned char>::CArray(unsigned int)` gives a zeroed buffer. The virtual `Compress`, `CompressAsImage`, `Decompress` and `SetQuality` of `CCompressorZlib` and `CACompressor` count unexpected calls. The constructors and destructors of `CBaseClass`, `CBaseClassNonCopyable`, `CCharString`, `CACompressor`, `CDataStream`, `CDataOutputStream` and `CCompressorZlib` are empty, and `GetRequiredWorkspaceSize` returns 0. `CTestStream` is the stream that records what is written.

**Comments.** The rows have new head comments; notes on the local classes are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00405FA0, 0x0052ADA0, 0x0052AE40, 0x00993AF0, 0x00993B10, 0x00993B20, 0x00993B50, 0x00993E00, 0x00993E50, 0x00994400, 0x009944A0, 0x00994700, 0x00994780, 0x00995DC0, 0x00995DF0, 0x00995E70, 0x009967E0, 0x00996990, 0x00996A40, 0x00996AF0, 0x00996B30, 0x00996BE0, 0x00996D80, 0x00996EA0, 0x00996ED0, 0x00996F00, 0x00996F30, 0x009971A0, 0x009971E0, 0x00997240, 0x009973C0, 0x009C7060, 0x00A3ACC0.
- Slot names against the homes: all 2069 slots of the 11 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 41 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- 0x009950F0, 0x00995770 and 0x009964E0 keep the made-up class `CDataInputStreamReader`; they stand in no class table and are kept for C_STREAMS_1.
- 0x00A99840 and 0x00A9BA70 (`C3DMeshFileSaver`) call the constructor 0x00996AF0 and the destructor 0x00996B30 by a name of a local class, `CMemoryDataOutputStreamMethods`, through their own lines in reloc_bindings.tsv. The names of the two homes are the same at HEAD and do not change here, so these two rows stay as they are. The proper call belongs in a kit of the mesh savers.
- 0x00A3AB90 `CCompressorZlib::SetStreamInput` keeps `void*` for its first argument, as at HEAD; the PDBs have `const void*`. The home needs its own row change.
- 0x0086B210 still calls 0x00993EB0 as `CDataOutputStreamWriter::WriteLong`, as at HEAD; the home already has the name `WriteSLONG`.
- The three constructors of `CMemoryDataInputStream`, 0x00994930, 0x00995EE0 and 0x00995F50, belong to the same source file but wait for a kit of their own, because written here they would bring a copy of the deleting destructor 0x00485420 that differs from Fable.exe; until then their files keep the HEAD text and their objects the short table 0x0123675C.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 41.
- Behaviour tests (`logs/kit_tests.log`): 41 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 41 rows pass, 0 stop.
- Call targets (step 4c): C_STREAMTAB_1: 154 references, 0 BAD, 0 BAD VALUE, 4 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out. The four go to two homes: three calls of `CCompressorZlib::SetStreamInput` 0x00A3AB90, whose home still has the first argument as `void*` where Ego_r.pdb and FableWin.pdb have `const void*`, and one call of `CDataInputStream::CopyTo` 0x009964E0, whose home is still named `CDataInputStreamReader::ReadWithChunking`. The addresses are those of Fable.exe; both homes stand under open work.
- Row data (step 4d): C_STREAMTAB_1: 41 rows read, 6 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 41 row objects, 0 clashes; 11 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_STREAMTAB_1 renamed homes 11 call sites 723 groups to look at 8. The eight groups were read call by call; 73 landed rows in them were compiled at HEAD and the name was read at the place of each call. 54 calls lie in landed rows: 52 have the name of the kit already (0x00993EB0 46, 0x00994400 5, 0x00994B40 1), 2 are those of 0x0086B210 (`CDataOutputStreamWriter::WriteLong`, as at HEAD, see open work). All other calls in the groups lie behind the end of the landed row before them, or in 0x005239CD, in functions that have no row yet.
- Local classes (`local_models.py`): 21 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 176 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00996D80, 0x009C7060, go from strong to pick-any: 2 with the reason in HOME_CHANGE.tsv (0x00996D80, 0x009C7060).
- Full gate, all steps, on this stage: GATES_PASS on 1ec865474c (`logs/land_check.log`).

## Landing

- Queue subject: land: the data streams and the zlib compressor write whole class tables, 41 rows
- Body: The constructors, destructors and deleting destructors of the file streams, of the memory output stream, of the compressed memory stream and of CCompressorZlib use the shared headers of their classes, and every class table that they write has the slots and the length of Fable.exe.
