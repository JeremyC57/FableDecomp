// std::list<NUISystem::CActionParam*>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0042AB1C, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053E860, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/ui_menu_entry.obj, symbol 7); one PDB set is enough. No other deleting destructor calls that
//   destructor. Callee is the list<CActionParam*> clear-and-free body (its pushers 0x0042B646 are list<CActionParam*>::push_back, PDB-named);
//   the row lies in ui_menu_entry.obj (0x0053E3C0..0x0053E8B0 CMenuEntry), where FableWin has the name.
// Callees: ??1?$_List_base@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@XZ 0x0042AB1C, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_LIST
#include "engine/NUISystem_CAction.h"
namespace std { template<> _List_base<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >::~_List_base(); }   // 0x0042AB1C
typedef std::list<NUISystem::CActionParam*> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
