// CThingBodyReorienter::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00863790, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCThingBodyReorienter@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00668850, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/thing_creature_base.obj, symbol 636); one PDB set is enough. No other deleting destructor calls
//   that destructor.
// Callees: ??1CThingBodyReorienter@@QAE@XZ 0x00863790, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#include "engine/CThingBodyReorienter.h"

namespace {
void EmitCThingBodyReorienterDeletingDestructor(CThingBodyReorienter* p)
{
    p->~CThingBodyReorienter();
}
}
