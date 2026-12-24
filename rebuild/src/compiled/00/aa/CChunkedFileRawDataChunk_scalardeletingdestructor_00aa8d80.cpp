// CChunkedFileRawDataChunk::`scalar deleting destructor'(unsigned int) -- stores the CChunkedFileRawDataChunk vtable, delete[]s the raw data block (+0x10), the inlined CChunkedFileChunk destructor stores its vtable, then CBaseClassNonCopyable::~CBaseClassNonCopyable and a free on bit 0
// Leaf: ??_GCChunkedFileRawDataChunk@@UAEPAXI@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA8D80, length 56 bytes (vtable 0x0129E4B8 slot 0).
// Callees: operator delete[] @ 0x00BFEB1C, CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300, operator delete @ 0x00BFE9BC.
// Name: Ego_r.pdb (as `??_E`) and FableWin.pdb; slot 0 of the CChunkedFileRawDataChunk vftable 0x0129E4B8 is the only reference. The catalog label
//   "CThingTrackNode::vector_deleting_destructor" is propagated.
// Shape: the `delete[] Data` of a byte array is a bare `operator delete[]` (no null test); the data word is loaded and pushed before the vtable store.
// TU: Option S, one compiland with 0x00AA8830 CChunkedFileSuperChunk::ReadFromFile, whose class table makes the compiler write this function; this row
//   adds no code.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
