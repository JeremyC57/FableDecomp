// C3DMeshFileGroupChunk::GetList() -- first element of the 8-byte vertex CArray at +0x30, or the array object itself when empty
// Leaf: ?GetList@C3DMeshFileGroupChunk@@QBEPBVC3DVertexBlend2@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC370, length 32 bytes.
// Callees: (none)
// Same shape as the landed GetList @ 0x00ABC420 (stride 32); here the element is 8 bytes (sar 3).
//
// Port (NF534 P6, 2026-11-30): the row-local C3DMeshFileGroupChunk view moves onto engine/C3DMeshFileGroupChunk.h (the landed siblings
//   0x00AB9F60 / 0x00ABA350's macro set: FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS declares the const accessor); self
//   ?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ -> Ego_r ?GetList@C3DMeshFileGroupChunk@@QBEPBVC3DVertexBlend2@@XZ (const). Retail returns the
//   first element when the CArray is non-empty, else the array object's own address (`mov eax,ecx` on the +0x30 member).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS
#include "engine/C3DMeshFileGroupChunk.h"

const C3DVertexBlend2* C3DMeshFileGroupChunk::GetList() const
{
    if ((unsigned long)VertexList.size() > 0)
        return &*VertexList.begin();
    return (const C3DVertexBlend2*)&VertexList;
}
