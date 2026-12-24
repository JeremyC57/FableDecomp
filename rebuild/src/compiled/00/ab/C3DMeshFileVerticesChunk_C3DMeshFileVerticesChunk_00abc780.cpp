// C3DMeshFileVerticesChunk::C3DMeshFileVerticesChunk() -- a "VERT" CChunkedFileChunk with an empty VertexList
// Leaf: ??0C3DMeshFileVerticesChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC780, 34 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x0129ECF8 (RTTI .?AVC3DMeshFileVerticesChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); FableWin.pdb / Ego_r.pdb
//   ??0C3DMeshFileVerticesChunk@@QAE@XZ; callers the C3DMeshFileXLoader constructor 0x00A9BBE0 and COptimisedPrimitive::CopyTo 0x00ACC490; Ego_r.pdb member VertexList (CArray<C3DVertex2>) at +0x10.
// Callees: CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EAFC "VERT").
// One unit per class: the functions of C3DMeshFileVerticesChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00ABC7B0 (destructor), 0x00ABC800 (CreateNewInstance) and 0x00ABEE10 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#include "engine/C3DMeshFileVerticesChunk.h"

C3DMeshFileVerticesChunk::C3DMeshFileVerticesChunk()
    : CChunkedFileChunk("VERT")
{
}

C3DMeshFileVerticesChunk::~C3DMeshFileVerticesChunk()
{
}

CChunkedFileChunk* C3DMeshFileVerticesChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileVerticesChunk);
}
