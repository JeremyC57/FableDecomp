// CChunkedFileRawDataChunk::CreateNewInstance() const -- the virtual factory: a new raw-data chunk of the same chunk type (both constructors
//   expanded: base vtable, Parent = 0, zeroed and copied type, derived vtable 0x0129E4B8, Data = ByteSize = 0); a failed operator new yields null.
// Leaf: ?CreateNewInstance@CChunkedFileRawDataChunk@@UBEPAVCChunkedFileChunk@@XZ
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA7850, length 87 bytes.
// Name: Ego_r.pdb and FableWin.pdb; slot 9 of the vtable 0x0129E4B8 (engine/CChunkedFileRawDataChunk.h). Was a row-local CChunkedFileRawDataChunk_Retail.
// Callees: operator new @ 0x00BFEA1A (0x18 bytes), CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0.
// TU: Option S, one compiland with 0x00AA8830 CChunkedFileSuperChunk::ReadFromFile (lib_chunked_file.obj in Ego_r and FableWin); this row adds no code.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
