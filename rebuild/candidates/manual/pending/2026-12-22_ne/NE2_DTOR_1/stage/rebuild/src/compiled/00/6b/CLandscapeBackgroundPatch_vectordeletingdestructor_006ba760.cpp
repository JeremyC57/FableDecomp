// CFaction::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x006BA6D0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCFaction@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BA760, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/faction_manager.obj, symbol 55); one PDB set is enough. No other deleting destructor calls that
//   destructor.
// Callees: ??1CFaction@@QAE@XZ 0x006BA6D0, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#include "engine/CFaction.h"

namespace {
void EmitCFactionDeletingDestructor(CFaction* p)
{
    p->~CFaction();
}
}
