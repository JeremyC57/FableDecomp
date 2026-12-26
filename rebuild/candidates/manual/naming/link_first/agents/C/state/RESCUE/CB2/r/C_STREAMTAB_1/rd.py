import os
CT=not os.path.exists(os.path.dirname(os.path.abspath(__file__))+'/no_ctors') if '__file__' in globals() else not os.path.exists('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_STREAMTAB_1/no_ctors')
TITLE='the data streams and the zlib compressor write whole class tables, NROWS rows'
SUBJECT='land: the data streams and the zlib compressor write whole class tables, NROWS rows'
BODY='The constructors, destructors and deleting destructors of the file streams, of the memory output stream, of the compressed memory stream and of CCompressorZlib use the shared headers of their classes, and every class table that they write has the slots and the length of Fable.exe.'
PROBLEM='The rows had local copies of the stream classes and of the compressor, with one virtual function or with others than Fable.exe has in the slots. Some stood on made-up classes (`CNamedDataStream`, `CDataInputStreamReader`, `CCompressorZlib_Retail`, `CCompressedMemoryDataInputStream_Retail`).'
ITEMS=['**One source file.** The functions of lib_data_stream.cpp that build and destroy the streams are written in the file of 0x00993B50, which held a part of them already; the others become thin rows of it. The order follows the procedures of lib_data_stream.obj in Ego_r.pdb.',
'**0x00996D80 is `CDataOutputStream::~CDataOutputStream`.** It destroys the `CCharString NewLine` at +4, stores the table 0x0129A69C of `CDataStream` and goes on to `~CBaseClassNonCopyable` 0x0099A300. The name `??1CDataOutputStream@@UAE@XZ` stands in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb; both PDBs mark it as written by the compiler. The row had the made-up class `CNamedDataStream`. The head comment of 0x00993B50 said that Fable.exe keeps no such function; it is corrected.',
'**0x00996990 and 0x00996A40** are the constructor and `OpenMemorySource` of `CCompressedMemoryDataInputStream` with `(const void*, unsigned long, long)` in Ego_r.pdb and FableWin.pdb; the rows had `(const void*, long, long)` of a made-up class.',
'**0x00994C80 is slot 6 of the table of `CDataInputStream`** (0x0129A6B0), `ReadNullTerminatedString`, virtual and public in the PDBs. The row had it as a member of the made-up class `CDataInputStreamReader`.',
'**0x009967E0 `WriteZlibCompressed`** uses engine/CDataOutputStream.h and engine/CCompressorZlib.h. It expands `WriteSLONG` 0x00993EB0 twice, a function of the same source file. The body stands in this file as an ordinary function, and 0x00993EB0 is a thin row of it; the home stays strong. At HEAD the row had a local stream class with a function `WriteLong` that is in no PDB.',
'**The compressor.** 0x00A3A7F0 `CompressStream` and 0x00A3A8C0 `FinishCompressStream(void*, unsigned long, bool&)` lose the made-up class; `SetupStream`, private in the PDBs, is expanded in the destructor 0x00A3ACC0. The copy constructor 0x009C7060 is written by the compiler; the row has a small helper of ours that makes the compiler write it.']
if CT: ITEMS=ITEMS+['**The three constructors of `CMemoryDataInputStream`** 0x00994930, 0x00995EE0 and 0x00995F50 expand functions that only this source file defines: the constructor 0x00993B50, `PeekData` 0x00995E70 and `GetLength` 0x00994B40. The copy of their deleting destructor is open work, see section 3.']
OPEN='- 0x009950F0, 0x00995770 and 0x009964E0 keep the made-up class `CDataInputStreamReader`; they stand in no class table and are kept for C_STREAMS_1.'
if CT: OPEN=OPEN+"""
- **One used copy that differs, open and not accepted: `CMemoryDataInputStream`'s deleting destructor in the file of 0x00993B50.** The home 0x00485420 (30 bytes) calls `~CDataStream` 0x00993B10. The file of 0x00993B50 sees the body of `~CDataStream`, so its copy expands it (36 bytes). The copy is new: at HEAD the three constructors stood in files of their own with local classes. The class table 0x0123675C of the object uses it. In our link the home is taken: link_order.txt has 0x00485420 on line 3850 and 0x00993B50 on line 33135. Line for link_order_first.tsv: `00485420 00993b50 ??_GCMemoryDataInputStream@@UAEPAXI@Z same True` (tabs between the fields).
- Evidence, not proof, that the object of Fable.exe had the same copy: 0x00996ED0, the deleting destructor of the base class `CDataInputStream` in the same source file, has the 36 bytes of our copy and the same three targets, the class table 0x0129A69C of `CDataStream` at +5, `~CBaseClassNonCopyable` 0x0099A300 at +0xA and `operator delete` 0x00BFE9BC at +0x17. The three constructors expand functions that only this file defines. A copy that the linker dropped cannot be seen in Fable.exe.
@CURES@
- Behaviour of the copy (`logs/control/emu_stream.py`): 60 runs, every block of home and copy run, same result, 4 of 4 deliberate mistakes found; DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt hold the lines for the gate. The 34 lines are one copy in one source file: 0x00993B50 and its 33 thin rows (14 with a claim of their own, 19 that join through its text) have the same compiler flags, and the copy has the same hash in all 34 objects.""".replace("@CURES@",open("/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_STREAMTAB_1/cures.txt").read().strip())
WHAT={'FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM':'the declaration of `OpenStream` (Ego_r.pdb, FableWin.pdb)','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE':'the declaration of `OpenStringSource` (Ego_r.pdb, FableWin.pdb)','FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE':'the declarations of the constructor 0x00996990 and of `OpenMemorySource` 0x00996A40','FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT':'the declarations of `CompressStream`, both `FinishCompressStream` and `SetupStream`'}
TESTS="""Six tests change. What a test checks is not made weaker; all 41 tests were run with the new text and pass.

| Test | Change | Reason |
|---|---|---|
| 0x00405FA0 `CDataInputStream::GetPosition` | stand-ins only (list A); the checks stay | the row includes the file of 0x00993B50, which now calls these functions outside |
| 0x009944A0 constructor of `CBufferedFileDataOutputStream` | stand-ins only (list A); the checks stay | the same |
| 0x009971E0 deleting destructor of `CBufferedFileDataOutputStream` | stand-ins only (list A); the checks stay | the same |
| 0x009945B0 `CMemoryDataOutputStream::GetPosition` | new; includes the row and calls the member on an object with a known value at +0x14 | the old test ran its own copy of the function, not the row |
| 0x00993EB0 `CDataOutputStream::WriteSLONG` | includes the row instead of a class of its own; stand-ins (list B); same value, same expected bytes, still one call of `Write` | the row is a thin row of 0x009967E0, whose file calls the compressor outside |
| 0x009967E0 `CDataOutputStream::WriteZlibCompressed` | includes the row instead of a copy of the function; stand-ins (list B); same three cases and expected values, and a check that the empty case writes nothing | the old test ran its own copy of the text, so it said nothing about the row |

List A, each counts a call that the test does not expect: `CFileDataInputStream::Close`, `InternalReadNextSourceChunk`, `NeedsBufferedRead`, `InternalReadUnbuffered`; `CFileDataOutputStream::SetPosition`, `GetPosition`, `Close`, `Write`; `CCompressorZlib::Compress`, `CompressAsImage`, `Decompress`, `SetStreamInput`, `Initialise`, `GetRequiredWorkspaceSize` and the destructor; `CACompressor::CompressAsImage`, `Compress`, `Decompress`, `SetQuality`, the constructor and the destructor.

List B: `CCompressorZlib::SetStreamInput` 0x00A3AB90, `HasStreamInput` 0x00A3A7E0, `CompressStream` 0x00A3A7F0 and `FinishCompressStream` 0x00A3A8C0 stand for a compressor that copies its input in chunks and ends with two bytes `Z`; `Initialise` resets it. `CArray<unsigned char>::CArray(unsigned int)` gives a zeroed buffer. The virtual `Compress`, `CompressAsImage`, `Decompress` and `SetQuality` of `CCompressorZlib` and `CACompressor` count unexpected calls. The constructors and destructors of `CBaseClass`, `CBaseClassNonCopyable`, `CCharString`, `CACompressor`, `CDataStream`, `CDataOutputStream` and `CCompressorZlib` are empty, and `GetRequiredWorkspaceSize` returns 0. `CTestStream` is the stream that records what is written."""
COMMENTS='The rows have new head comments; notes on the local classes are gone.'

ITEMS.append("""**Rows that join without a change of their own.** They are landed thin rows; their compiled text changes because the file that they include changes. Their own text, names and tests stay.

| Rows | Joined through the text of |
|---|---|
| 0x0052AE40 | 0x0052ADA0 |
| 0x00405FA0 0x00993AF0 0x00993B10 0x00993B20 0x00993E00 0x00993E50 0x009944A0 0x00995DC0 0x00995DF0 0x00995E70 0x00996AF0 0x00996B30 0x00996BE0 0x00996EA0 0x00996ED0 0x00996F00 0x009971E0 0x00997240 0x009973C0 | 0x00993B50 |""")
OPEN=OPEN+"""
- 0x00A99840 and 0x00A9BA70 (`C3DMeshFileSaver`) call the constructor 0x00996AF0 and the destructor 0x00996B30 by a name of a local class, `CMemoryDataOutputStreamMethods`, through their own lines in reloc_bindings.tsv. The names of the two homes are the same at HEAD and do not change here, so these two rows stay as they are. The proper call belongs in a kit of the mesh savers."""

ITEMS.insert(4,'**0x009945B0 `GetPosition` is slot 2 of the table of `CMemoryDataOutputStream`** (0x0129A788). The row had it as a free function `CMemoryDataOutputStream_GetPosition`; both PDBs have it as a public virtual member.')
if not CT: OPEN=OPEN+"""
- 0x0086B210 still calls 0x00993EB0 as `CDataOutputStreamWriter::WriteLong`, as at HEAD; the home already has the name `WriteSLONG`.
- The three constructors of `CMemoryDataInputStream`, 0x00994930, 0x00995EE0 and 0x00995F50, belong to the same source file but wait for a kit of their own, because written here they would bring a copy of the deleting destructor 0x00485420 that differs from Fable.exe; until then their files keep the HEAD text and their objects the short table 0x0123675C."""

ITEMS.append("""**Two homes become pick-any because the compiler wrote them.** The four conditions of EXTRA_RULES 2026-12-19 (extended to copy constructors on 2026-12-22), one by one:

| Condition | 0x00996D80 `~CDataOutputStream` | 0x009C7060 copy constructor of `CCompressorZlib` |
|---|---|---|
| flag in the class record | compiler-generated in Ego_r.pdb and FableWin.pdb | compiler-generated in Ego_r.pdb and FableWin.pdb; the argument of that record is `const CCompressorZlib&`, the other two constructors are written |
| code in Fable.exe | no store of the own table 0x0129A6E0; the only table stored is 0x0129A69C of the base `CDataStream` at 0x00996D8B, from its expanded destructor | memberwise copy; the tables of the base (0x009C7068) and of the class (0x009C708E) are stored as the compiler does it |
| match | byte-equal, relocations equal | byte-equal, relocations equal |
| name | `??1CDataOutputStream@@UAE@XZ` in FableWin.pdb and Ego_d.pdb | `??0CCompressorZlib@@QAE@ABV0@@Z` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb |""")
