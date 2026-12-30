// CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk&) -- the private copy constructor: an empty super chunk of the
//   same chunk type; the sub-chunks and registered types of the source are not copied, and CurrentChunkIndex is left as it is
// Leaf: ??0CChunkedFileSuperChunk@@AAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA83B0, 72 bytes. Written in lib_chunked_file.cpp, lines 283-284 in FableWin.pdb.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0. The base constructor 0x00AA7590 is expanded; it gets ChunkType (+0x04) of the source.
// Name: Ego_r.pdb and FableWin.pdb, private. The body reads its argument at +4, which is ChunkType of another chunk.
// Layout: SubChunks +0x10 and RegisteredSubChunkTypes +0x1C (12-byte arrays), CurrentChunkIndex +0x28.
// Class tables it stores: 0x0129E474 (CChunkedFileChunk), 0x0129E4F0 (CChunkedFileSuperChunk).
// Flags: /GS
// The file of 0x00AA8830 holds the code: the functions of that source file which expand each other stand there together.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
