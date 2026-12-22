// NEnvironmentInternal::CEnvironmentThemePriorityStack::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x006B6AF0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEnvironmentThemePriorityStack@NEnvironmentInternal@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B6E70, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/environment.obj, symbol 423); one PDB set is enough. No other deleting destructor calls that
//   destructor. The callee is ~vector<CEnvironmentThemePriorityStackEntry>, but no PDB has ??_G of that vector. CEnvironmentThemePriorityStack
//   {CArray<...StackEntry> Ents} (Ego_r layout, one member) compiles alike, and the previous body 0x006B6E10 is
//   __uninitialized_copy<CEnvironmentThemePriorityStack*>.
// Callees: ??1?$vector@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@@std@@@std@@QAE@XZ 0x006B6AF0, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CEnvironmentThemePriorityStack.h"

namespace {
void EmitCEnvironmentThemePriorityStackDeletingDestructor(NEnvironmentInternal::CEnvironmentThemePriorityStack* p)
{
    p->~CEnvironmentThemePriorityStack();
}
}
