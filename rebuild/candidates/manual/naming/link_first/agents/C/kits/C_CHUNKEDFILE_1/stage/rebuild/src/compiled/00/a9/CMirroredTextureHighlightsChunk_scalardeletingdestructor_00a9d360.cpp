// CMirroredTextureHighlightsChunk::`scalar deleting destructor'(unsigned int flags) -- this class's vptr, free the TriangleVertexIndexList storage, the CChunkedFileChunk destructor, then free this when bit 0 of flags is set
// Leaf: ??_GCMirroredTextureHighlightsChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D360, 54 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0129E0E0 (RTTI .?AVCMirroredTextureHighlightsChunk@@, bases CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GCMirroredTextureHighlightsChunk@@UAEPAXI@Z and
//   ??1CMirroredTextureHighlightsChunk@@UAE@XZ; member TriangleVertexIndexList (CArray<unsigned long>) at retail +0x10.
// Callees: free 0x00BFEA14 (the CArray's inline destructor: the trivially destroyed elements fold away), CChunkedFileChunk::~CChunkedFileChunk
//   0x00AA75C0, operator delete 0x00BFE9BC.
// Option S thin row: the unit 0x00AC4FE0 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ac/CMirroredTextureHighlightsChunk_CreateNewInstance_00ac4fe0.cpp"
