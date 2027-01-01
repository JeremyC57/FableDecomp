// std::list<long>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0042AB73, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053E880, 30 bytes, thiscall, `ret 4`. Non-virtual form; compiler-generated.
// Name: FableWin.pdb 0x02287680 has this spelling; one PDB set is enough. The row lies in ui_menu_entry.obj (0x0053E3C0..0x0053E8B0 CMenuEntry) behind
//   the same function of list<CActionParam*> 0x0053E860, and the landed ~CMenuEntry 0x0053E4E0 writes it too: it deletes a list<long>.
// Callees: ??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ 0x0042AB73, operator delete 0x00BFE9BC. Nothing in Fable.exe refers to this copy
//   (~CMenuEntry has the `delete` expanded).
// Was ?VecDel@T@@QAEPAXI@Z, a member of a local struct T.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std { template<> _List_base<long, allocator<long> >::~_List_base(); }   // 0x0042AB73
typedef std::list<long> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
