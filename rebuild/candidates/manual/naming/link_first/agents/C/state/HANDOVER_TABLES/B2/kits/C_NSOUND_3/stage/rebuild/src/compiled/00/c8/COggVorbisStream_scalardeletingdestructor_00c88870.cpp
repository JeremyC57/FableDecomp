// COggVorbisStream::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the destructor (0x00C885C0), then the CRT's operator delete (0x00BFE9BC) when bit 0 of the flags is set; returns `this`
// Leaf: ??_GCOggVorbisStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C88870, 28 bytes (+ int3 padding), thiscall `ret 4`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 445 "0xC88870 = COggVorbisStream scalar deleting dtor"): slot 0 of the
//   COggVorbisStream vtable 0x012BF1C4 (its only reference), stored by agent445's landed constructor 0x00C88780; it calls
//   COggVorbisStream::~COggVorbisStream 0x00C885C0 and frees with the CRT's 0x00BFE9BC (libpk's streams have no class
//   allocator). The landed CAInputProcess name is a propagated manifest label; descriptive names (libpk: no PDB/RTTI).
// Shape: a thin row of the constructor 0x00C88780, which stores the class table 0x012BF1C4: its object holds this function.
// Flags: /EHsc
#include "../src/compiled/00/c8/COggVorbisStream_COggVorbisStream_00c88780.cpp"
