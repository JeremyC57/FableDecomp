// C3DMeshFileVerticesChunk::GetList() const -- the first vertex of VertexList (CArray<C3DVertex2> at +0x10, 32-byte vertices), or the array object's own address when it is empty
// Leaf: ?GetList@C3DMeshFileVerticesChunk@@QBEPBVC3DVertex2@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC420, 20 bytes: count = (end-begin)>>5 through a reference to the array (`lea eax,[ecx+N]` first, so empty returns the array's address), else begin; ret.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetList@C3DMeshFileVerticesChunk@@QBEPBVC3DVertex2@@XZ (public const), declared
//   at this address by the shared header (FABLE_RETAIL_C3DPRIMITIVE2_LOADER); the landed caller 0x00A91640 binds this spelling here.
//   Was the stand-in ?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ (also defined by 0x00ABC370, a strong duplicate).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#include "fable_string.h"
#include "engine/C3DMeshFileVerticesChunk.h"

const C3DVertex2* C3DMeshFileVerticesChunk::GetList() const
{
    const CArray<C3DVertex2>& list = VertexList;
    if (list.size() > 0)
        return list.begin();
    return reinterpret_cast<const C3DVertex2*>(&list);
}
