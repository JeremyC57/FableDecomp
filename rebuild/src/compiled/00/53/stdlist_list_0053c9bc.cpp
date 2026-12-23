// std::_List_base<NUISystem::CList*, std::allocator<NUISystem::CList*> >::~_List_base() -- STLport 4.6 list base destructor: clear the nodes (0x004855A3), then free the sentinel
// Leaf: ??1?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C9BC, 23 bytes, size-optimised TU.
// Element type: the only reference is the atexit thunk 0x01228E44 of NUISystem::CList::GPreviousSelected, a list<NUISystem::CList*>; the callee
//   0x004855A3 is _List_base<NUISystem::CList*>::clear.
// Model: explicit instantiation of the shared header, clear declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CList; }
template std::_List_base<NUISystem::CList*, std::allocator<NUISystem::CList*> >::~_List_base();
