// COpinionReactionManager::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x004AC800, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCOpinionReactionManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ACA70, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/world.obj, symbol 571); one PDB set is enough. No other deleting destructor calls that
//   destructor.
// Callees: ??1COpinionReactionManager@@QAE@XZ 0x004AC800, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR
#include "engine/COpinionReactionManager.h"

namespace {
void EmitCOpinionReactionManagerDeletingDestructor(COpinionReactionManager* p)
{
    p->~COpinionReactionManager();
}
}
