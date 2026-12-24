// C3DMeshFileSmoothingGroupsChunk::C3DMeshFileSmoothingGroupsChunk() -- a "SMTH" CChunkedFileChunk with an empty FaceGroupsList
// Leaf: ??0C3DMeshFileSmoothingGroupsChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC470, 34 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x0129EC28 (RTTI .?AVC3DMeshFileSmoothingGroupsChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); FableWin.pdb / Ego_r.pdb
//   ??0C3DMeshFileSmoothingGroupsChunk@@QAE@XZ; callers the C3DMeshFileXLoader constructor 0x00A9BBE0; Ego_r.pdb member FaceGroupsList (CArray<unsigned long>) at +0x10.
// Callees: CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EB04 "SMTH").
// One unit per class: the functions of C3DMeshFileSmoothingGroupsChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00ABC4A0 (destructor), 0x00ABC500 (CreateNewInstance) and 0x00ABECB0 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILESMOOTHINGGROUPSCHUNK
#include "engine/C3DMeshFileSmoothingGroupsChunk.h"

C3DMeshFileSmoothingGroupsChunk::C3DMeshFileSmoothingGroupsChunk()
    : CChunkedFileChunk("SMTH")
{
}

C3DMeshFileSmoothingGroupsChunk::~C3DMeshFileSmoothingGroupsChunk()
{
}

CChunkedFileChunk* C3DMeshFileSmoothingGroupsChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileSmoothingGroupsChunk);
}
