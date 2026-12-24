// C3DMeshFileTrianglesChunk::`scalar deleting destructor'(unsigned int flags) -- this class's vptr, free the TriangleList storage, the CChunkedFileSuperChunk destructor, then free this when bit 0 of flags is set
// Leaf: ??_GC3DMeshFileTrianglesChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABEE50, 54 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0129ED34 (RTTI .?AVC3DMeshFileTrianglesChunk@@, bases CChunkedFileSuperChunk : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GC3DMeshFileTrianglesChunk@@UAEPAXI@Z and
//   ??1C3DMeshFileTrianglesChunk@@UAE@XZ; member TriangleList (CArray<C3DTriangle2>) at retail +0x2C.
// Callees: free 0x00BFEA14 (the CArray's inline destructor: the trivially destroyed elements fold away), CChunkedFileSuperChunk::~CChunkedFileSuperChunk
//   0x00AA8490, operator delete 0x00BFE9BC.
// Option S thin row: the unit 0x00ABC860 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileTrianglesChunk_C3DMeshFileTrianglesChunk_00abc860.cpp"
