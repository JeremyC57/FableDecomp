// C3DGroup2::Resize(unsigned long size) -- resize the group's vertex blends (+0x04)
// Leaf: ?Resize@C3DGroup2@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC41D0, 80 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb; landed caller CParticleProgram::ReadGroups 0x00AE3A60.
// Callees: vector<C3DVertexBlend2>::erase 0x00ABEA40 and _M_fill_insert 0x00AC42F0; resize(n) and resize(n, x) are expanded. The two frame words of the
//   default element are never written: the element class has no initialising constructor.
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DGROUP2_RESIZE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/C3DGroup2.h"

void C3DGroup2::Resize(unsigned long size)
{
    VertexBlends.resize(size);
}
