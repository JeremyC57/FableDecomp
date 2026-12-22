// CLocalDetailCacheMap::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00BDED60, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLocalDetailCacheMap@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B59D10, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object Debug/Engine_Local_Detail_Generator.obj, symbol 9); one PDB set is enough.
// Callees: ??1CLocalDetailCacheMap@@QAE@XZ 0x00BDED60, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_DTOR_DECL
#include "engine/CLocalDetailCacheMap.h"

namespace {
void EmitCLocalDetailCacheMapDeletingDestructor(CLocalDetailCacheMap* p)
{
    p->~CLocalDetailCacheMap();
}
}
