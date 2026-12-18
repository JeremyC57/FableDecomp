// std::_List_iterator<NUISystem::CActionParam*, std::_Nonconst_traits<NUISystem::CActionParam*> >::operator--(int) -- postfix
//   decrement: step the iterator to the previous node and return the old position
// Leaf: ??F?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU01@H@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042899B, 16 bytes, thiscall `ret 8` (hidden return slot + the postfix int):
//   mov edx,[ecx] ; mov eax,[edx+4] ; mov [ecx],eax ; mov eax,[esp+4] ; mov [eax],edx.
// Identity: STLport 4.6 _list.h `_Self operator--(int) { _Self __tmp = *this; _M_decr(); return __tmp; }`. reloc_bindings binds this
//   spelling -> 0x0042899B from the landed caller 0x0041E6D3 NUISystem::CManager::Action (the ADD_CHILD case calls it out of line;
//   stlport/fable_containers.h FABLE_RETAIL_STLP_LIST_REVERSE note); the element type is that caller's list<NUISystem::CActionParam*>.
//   The landed free `op_dec_post_0042899b` and its catalog label (a Dinkumware _List_const_iterator<CVsyncCallbackTimer::CPendingQuery>)
//   were placeholders.
// Shape: explicit instantiation emits the header's inline member as its own COMDAT (pick-any, as the caller's copy).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#include "stlport/fable_containers.h"

namespace NUISystem { class CActionParam; }

template std::_List_iterator<NUISystem::CActionParam*, std::_Nonconst_traits<NUISystem::CActionParam*> >
    std::_List_iterator<NUISystem::CActionParam*, std::_Nonconst_traits<NUISystem::CActionParam*> >::operator--(int);
