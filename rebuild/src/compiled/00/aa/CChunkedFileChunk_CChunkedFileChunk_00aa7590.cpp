// CChunkedFileChunk::CChunkedFileChunk(const char* chunktype) -- a chunk without parent; the four bytes of the chunk type are copied into the
//   zeroed five-byte ChunkType. Vtable 0x0129E474 (RTTI: CChunkedFileChunk).
// Leaf: ??0CChunkedFileChunk@@IAE@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA7590, length 47 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. memset(5)/memcpy(4) are the intrinsics (dword + byte zero, dword copy).
// CBaseClassNonCopyable: the engine's polymorphic root (vtable @ 0x0129A7C4 in the ctor, 0x01231710 in the dtor);
// both members are out of line in retail.
// Flags: /GS
// Written in lib_chunked_file.cpp, lines 161-164 in FableWin.pdb. The file of 0x00AA8830 holds the code: the functions of that source file which
// expand each other stand there together.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
