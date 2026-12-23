// std::_List_base<NUISystem::CObserver*>::~_List_base() -- STLport list base destructor: clear the nodes (0x0042A1E3, out of line) then free the
//   sentinel node
// Leaf: ??1?$_List_base@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042AC25, 23 bytes, size-optimised TU (`pop ecx` after the free).
// Name: the STLport 4.6 _list.h spelling. Element: called by NUISystem::CObservable::SetEvent 0x0055CB10 on its local copies of the observer lists
//   and by ~CObservable 0x0042BEC0 on its two members. 0x0042B702 (a jump to this one) is ~list. Form of the landed 0x0042AB1C. Was a row-local
//   list_T_0042ac25.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CObserver; }
template std::_List_base<NUISystem::CObserver*, std::allocator<NUISystem::CObserver*> >::~_List_base();
