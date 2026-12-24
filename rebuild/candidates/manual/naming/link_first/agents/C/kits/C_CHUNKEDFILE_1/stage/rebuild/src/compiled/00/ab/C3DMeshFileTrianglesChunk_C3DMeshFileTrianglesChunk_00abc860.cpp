// C3DMeshFileTrianglesChunk::C3DMeshFileTrianglesChunk() -- a "TRIS" CChunkedFileSuperChunk with an empty TriangleList
// Leaf: ??0C3DMeshFileTrianglesChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC860, 34 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x0129ED34 (RTTI .?AVC3DMeshFileTrianglesChunk@@ : CChunkedFileSuperChunk : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); FableWin.pdb / Ego_r.pdb
//   ??0C3DMeshFileTrianglesChunk@@QAE@XZ; callers the C3DMeshFileXLoader constructors 0x00A9BBE0 / 0x00AA5C80 and COptimisedPrimitive::CopyTo 0x00ACC490; Ego_r.pdb member TriangleList (CArray<C3DTriangle2>) at +0x2C.
// Callees: CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char*) 0x00AA8360 (literal 0x0129DF28 "TRIS").
// One unit per class: the functions of C3DMeshFileTrianglesChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00ABC890 (destructor), 0x00ABC8E0 (CreateNewInstance) and 0x00ABEE50 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_GETCHUNKINFO
#include "engine/C3DMeshFileTrianglesChunk.h"

C3DMeshFileTrianglesChunk::C3DMeshFileTrianglesChunk()
    : CChunkedFileSuperChunk("TRIS")
{
}

C3DMeshFileTrianglesChunk::~C3DMeshFileTrianglesChunk()
{
}

CChunkedFileChunk* C3DMeshFileTrianglesChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileTrianglesChunk);
}
