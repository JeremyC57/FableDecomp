// std::_List_base<NUISystem::CObserver*>::clear() -- STLport list clear: free every node after the sentinel (the element is a pointer: no
//   element destructor), then link the sentinel to itself
// Leaf: ?clear@?$_List_base@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A1E3, 39 bytes, size-optimised TU; free 0x00BFEA14.
// Name: the STLport 4.6 _list.c spelling (STL instances have no PDB names). Element from its caller ~_List_base<CObserver*> 0x0042AC25, which
//   NUISystem::CObservable::SetEvent 0x0055CB10 and ~CObservable 0x0042BEC0 use on the observer lists. Was the generated name clear_0042a1e3.
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST); the pattern of the sibling 0x0042A141.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CObserver; }
template void std::_List_base<NUISystem::CObserver*, std::allocator<NUISystem::CObserver*> >::clear();
