// CChunkedFileSuperChunk::~CChunkedFileSuperChunk() -- take all sub-chunks out, destroy the two arrays, then the expanded empty ~CChunkedFileChunk
// Leaf: ??1CChunkedFileSuperChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA8490, 95 bytes. Written in lib_chunked_file.cpp, lines 290-292 in FableWin.pdb.
// Callees: RemoveAllSubChunks 0x00AA8400, std::__destroy_aux 0x00AA9140 (twice), free 0x00BFEA14 (twice), ~CBaseClassNonCopyable 0x0099A300.
// Name: Ego_r.pdb and FableWin.pdb, public and virtual.
// Layout: SubChunks +0x10 and RegisteredSubChunkTypes +0x1C (12-byte arrays), destroyed in reverse order; free only for an array that has a block.
// Class tables it stores: 0x0129E4F0 (CChunkedFileSuperChunk), then 0x0129E474 (CChunkedFileChunk).
// Flags: /GS
// The file of 0x00AA8830 holds the code: the functions of that source file which expand each other stand there together.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
