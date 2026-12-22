// CLocalDetailPrimitiveMeshZSpriteBatch::CObject::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00BFBBF0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCObject@CLocalDetailPrimitiveMeshZSpriteBatch@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFBD20, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object Debug/Engine_Local_Detail_Primitives.obj, symbol 94); one PDB set is enough.
// Callees: ??1CObject@CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@XZ 0x00BFBBF0, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"

namespace {
void EmitCObjectDeletingDestructor(CLocalDetailPrimitiveMeshZSpriteBatch::CObject* p)
{
    p->~CObject();
}
}
