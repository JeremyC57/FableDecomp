// CChunkedFileRawDataChunk::~CChunkedFileRawDataChunk() -- raw-data chunk dtor: delete[] the chunk bytes, then the inline ~CChunkedFileChunk and ~CBaseClassNonCopyable
// Leaf: ??1CChunkedFileRawDataChunk@@UAE@XZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7710.
// Identity: Ego_r.pdb ??1CChunkedFileRawDataChunk@@UAE@XZ; base dtor ~CChunkedFileChunk 0x00AA75C0 is empty and inlined here.
// Shape: `delete[] Data;` then the inline base destructors (overlay FABLE_RETAIL_CCHUNKEDFILERAWDATACHUNK).
// Option S thin row of the unit 0x00AA8830 (CChunkedFileSuperChunk::ReadFromFile): that unit defines this destructor strongly already,
// and the unit also holds ~CChunkedFileChunk (0x00AA75C0); this row has no code of its own.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
