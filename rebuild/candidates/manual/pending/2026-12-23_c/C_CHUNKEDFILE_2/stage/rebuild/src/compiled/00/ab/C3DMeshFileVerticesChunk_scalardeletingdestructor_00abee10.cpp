// C3DMeshFileVerticesChunk::`scalar deleting destructor'(unsigned int flags) -- this class's vptr, free the VertexList storage, the CChunkedFileChunk destructor, then free this when bit 0 of flags is set
// Leaf: ??_GC3DMeshFileVerticesChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABEE10, 54 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0129ECF8 (RTTI .?AVC3DMeshFileVerticesChunk@@, bases CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GC3DMeshFileVerticesChunk@@UAEPAXI@Z and
//   ??1C3DMeshFileVerticesChunk@@UAE@XZ; member VertexList (CArray<C3DVertex2>) at retail +0x10.
// Callees: free 0x00BFEA14 (the CArray's inline destructor: the trivially destroyed elements fold away), CChunkedFileChunk::~CChunkedFileChunk
//   0x00AA75C0, operator delete 0x00BFE9BC.
// Option S thin row: the unit 0x00ABC780 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileVerticesChunk_C3DMeshFileVerticesChunk_00abc780.cpp"
