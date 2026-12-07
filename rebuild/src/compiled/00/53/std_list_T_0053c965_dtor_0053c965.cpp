// std::_List_base<std::pair<long,long>, std::allocator<std::pair<long,long> > >::~_List_base() -- STLport list base destructor: clear the
//   nodes (out-of-line _List_base::clear @ 0x0053C8A9) then free the sentinel node
// Leaf: ??1?$_List_base@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C965, 23 bytes (`mov esi,ecx ; call clear ; if (sentinel) free(sentinel)`), size-optimised TU
//   (`pop ecx`).
// Identity: the destructor of the same list<pair<long,long> > instance as the constructor 0x0053C94A (CList::SaveState 0x0053852B destroys
//   its local CListState::Structure through it). STLport 4.6's ~list is empty and inline; the clear + deallocate body is ~_List_base's
//   (_list.h), as the landed ~_List_base<long> 0x0042AB73. STL instances have no PDB names (plain STLport spelling). Was the stand-in
//   ??1list_T_0053c965@std@@QAE@XZ (catalog std::list<T_0053c965>::~list).
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST; FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE: clear declared only, called out of
//   line as retail does); the explicit instantiation emits the destructor as its own COMDAT.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
template std::_List_base<std::pair<long, long>, std::allocator<std::pair<long, long> > >::~_List_base();
