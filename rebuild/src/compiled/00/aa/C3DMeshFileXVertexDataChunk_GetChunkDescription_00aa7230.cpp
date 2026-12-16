// C3DMeshFileXVertexDataChunk::GetChunkDescription() const -- the chunk's description string "Vertex Buffer Data", returned by value
// Leaf: ?GetChunkDescription@C3DMeshFileXVertexDataChunk@@UBE?BVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA7230; the hidden return buffer gets CCharString(const char*, long) 0x0099EBF0 with -1.
// Identity (P4A_E3E): slot 1 of C3DMeshFileXVertexDataChunk's vftable 0x0129E33C (rebuild/manifest/rtti-vtables-full.tsv); the Ego_r.pdb and
//   FableWin.pdb name sets (const CCharString return, as the landed siblings 0x00AA7050 / 0x00AA7350). Was the made-up
//   ?GetChunkDescription@C3DMeshFileXVertexDataChunk_Methods@@QBE?AVCCharString@@XZ on a `_Methods` stand-in, whose TU also defined a strong
//   stand-in body of ??0CCharString@@QAE@PBDJ@Z (T3 nf318 / nf321): the class now comes from the shared engine/C3DMeshFileXVertexDataChunk.h
//   retail branch and CCharString from the shared fable_string.h (declaration only), so the stand-in body is gone.
// Literal (NF413, 2026-11-25): HEAD cast the retail address (const char*)0x0129E368; it is now the literal spelled from retail's bytes
//   at 0x0129E368 (narrow "Vertex Buffer Data", NUL-terminated).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#include "engine/C3DMeshFileXVertexDataChunk.h"

const CCharString C3DMeshFileXVertexDataChunk::GetChunkDescription() const
{
    return CCharString("Vertex Buffer Data", -1);
}
