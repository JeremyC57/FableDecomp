// C3DMeshFileGroupChunk::C3DMeshFileGroupChunk() -- base chunk "VGRP", BoneIndex = -1, empty vertex CArray
// Leaf: ??0C3DMeshFileGroupChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC650, length 48 bytes.
// Callees: 0x00AA8360 CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char*)
// The out-of-line copy of the inline constructor (CreateNewInstance @ 0x00ABC6E0 inlines the same body).
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
// One unit per class: the functions of C3DMeshFileGroupChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00ABC680 (destructor), 0x00ABC6E0 (CreateNewInstance) and 0x00ABEDD0 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#include "engine/C3DMeshFileGroupChunk.h"

C3DMeshFileGroupChunk::C3DMeshFileGroupChunk()
    : CChunkedFileSuperChunk("VGRP")
{
    BoneIndex = -1;
}

C3DMeshFileGroupChunk::~C3DMeshFileGroupChunk()
{
}

CChunkedFileChunk* C3DMeshFileGroupChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileGroupChunk);
}
