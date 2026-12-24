// C3DMeshFileUniqueVerticesChunk::C3DMeshFileUniqueVerticesChunk() -- a "UNIV" CChunkedFileChunk with an empty UniqueVerticesList
// Leaf: ??0C3DMeshFileUniqueVerticesChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC560, 34 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x0129EC6C (RTTI .?AVC3DMeshFileUniqueVerticesChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); FableWin.pdb / Ego_r.pdb
//   ??0C3DMeshFileUniqueVerticesChunk@@QAE@XZ; callers the C3DMeshFileXLoader constructor 0x00A9BBE0; Ego_r.pdb member UniqueVerticesList (CArray<unsigned long>) at +0x10.
// Callees: CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EB0C "UNIV").
// One unit per class: the functions of C3DMeshFileUniqueVerticesChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00ABC590 (destructor), 0x00ABC5F0 (CreateNewInstance) and 0x00ABECF0 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK
#include "engine/C3DMeshFileUniqueVerticesChunk.h"

C3DMeshFileUniqueVerticesChunk::C3DMeshFileUniqueVerticesChunk()
    : CChunkedFileChunk("UNIV")
{
}

C3DMeshFileUniqueVerticesChunk::~C3DMeshFileUniqueVerticesChunk()
{
}

CChunkedFileChunk* C3DMeshFileUniqueVerticesChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileUniqueVerticesChunk);
}
