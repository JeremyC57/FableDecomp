// C3DMeshFileGroupChunk::GetList() const -- the first vertex blend of VertexList (CArray<C3DVertexBlend2> at +0x30), or the array object's own address when it is empty
// Leaf: ?GetList@C3DMeshFileGroupChunk@@QBEPBVC3DVertexBlend2@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC370, 20 bytes: count = (end-begin)>>3 through a reference to the array (`lea eax,[ecx+N]` first, so empty returns the array's address), else begin; ret.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetList@C3DMeshFileGroupChunk@@QBEPBVC3DVertexBlend2@@XZ (public const), declared
//   at this address by the shared header (wfA3, FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS); the landed caller 0x00AC4150 binds this spelling here.
//   Was the stand-in ?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ (also defined by 0x00ABC420, a strong duplicate).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS
#include "engine/C3DMeshFileGroupChunk.h"

const C3DVertexBlend2* C3DMeshFileGroupChunk::GetList() const
{
    const CArray<C3DVertexBlend2>& list = VertexList;
    if (list.size() > 0)
        return list.begin();
    return reinterpret_cast<const C3DVertexBlend2*>(&list);
}
