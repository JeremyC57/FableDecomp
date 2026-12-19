// C3DGroup2::GetVertexBlends() -- the first vertex blend of VertexBlends (CArray<C3DVertexBlend2> at +0x04), or the array object's own address when it is empty
// Leaf: ?GetVertexBlends@C3DGroup2@@QAEPAVC3DVertexBlend2@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4080, 20 bytes: count = (end-begin)>>3 through a reference to the array (`lea eax,[ecx+N]` first, so empty returns the array's address), else begin; ret.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetVertexBlends@C3DGroup2@@QAEPAVC3DVertexBlend2@@XZ (public); both PDBs place it
//   directly before PeekVertexBlends, as retail 0x00AC4080 / 0x00AC40A0; the landed caller 0x00AE3A60 binds this spelling here.
//   Was the stand-in ?GetList@GroupChunk8@@QAEPAXXZ (also defined by 0x00AC40A0, a strong duplicate).
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DGROUP2_VERTEXBLENDS
#include "engine/C3DGroup2.h"

C3DVertexBlend2* C3DGroup2::GetVertexBlends()
{
    CArray<C3DVertexBlend2>& list = VertexBlends;
    if (list.size() > 0)
        return list.begin();
    return reinterpret_cast<C3DVertexBlend2*>(&list);
}
