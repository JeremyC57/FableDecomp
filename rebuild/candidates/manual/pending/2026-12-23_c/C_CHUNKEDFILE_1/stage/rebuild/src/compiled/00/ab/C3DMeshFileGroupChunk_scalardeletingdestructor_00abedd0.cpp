// C3DMeshFileGroupChunk::`scalar deleting destructor'(unsigned int flags) -- this class's vptr, free the VertexList storage, the CChunkedFileSuperChunk destructor, then free this when bit 0 of flags is set
// Leaf: ??_GC3DMeshFileGroupChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABEDD0, 54 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0129ECB8 (RTTI .?AVC3DMeshFileGroupChunk@@, bases CChunkedFileSuperChunk : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GC3DMeshFileGroupChunk@@UAEPAXI@Z and
//   ??1C3DMeshFileGroupChunk@@UAE@XZ; member VertexList (CArray<C3DVertexBlend2>) at retail +0x30.
// Callees: free 0x00BFEA14 (the CArray's inline destructor: the trivially destroyed elements fold away), CChunkedFileSuperChunk::~CChunkedFileSuperChunk
//   0x00AA8490, operator delete 0x00BFE9BC.
// Option S thin row: the unit 0x00ABC650 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileGroupChunk_C3DMeshFileGroupChunk_00abc650.cpp"
