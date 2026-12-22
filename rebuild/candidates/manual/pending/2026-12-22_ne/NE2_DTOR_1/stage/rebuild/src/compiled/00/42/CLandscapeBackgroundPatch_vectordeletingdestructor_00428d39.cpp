// NUISystem::CAction::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0053FD00, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAction@NUISystem@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00428D39, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_in_game_menu.obj, symbol 267); one PDB set is enough. No other deleting destructor calls
//   that destructor. Calls 0053fd00, landed ??1CAction@NUISystem@@QAE@XZ the only other caller is
//   CCountedPointer<NUISystem::CAction>::DeleteData 0x00429F43 (PDB-named).
// Callees: ??1CAction@NUISystem@@QAE@XZ 0x0053FD00, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#include "engine/NUISystem_CAction.h"

namespace {
void EmitCActionDeletingDestructor(NUISystem::CAction* p)
{
    p->~CAction();
}
}
