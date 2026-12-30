// std::list<long>::`scalar deleting destructor'(unsigned int)
// Leaf: ??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053E880, 30 bytes, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: ~_List_base<long> 0x0042AB73.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std { template<> _List_base<long, allocator<long> >::~_List_base(); }   // 0x0042AB73
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(std::list<long>* object) { delete object; }
}
