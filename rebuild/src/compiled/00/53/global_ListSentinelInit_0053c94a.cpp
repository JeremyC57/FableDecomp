// std::_List_base<std::pair<long,long>, std::allocator<std::pair<long,long> > >::_List_base(const allocator&) -- STLport list base
//   constructor: allocate the sentinel node and link it to itself (an empty list<pair<long,long> >)
// Leaf: ??0?$_List_base@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@JJ@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C94A, 27 bytes, `ret 4`, size-optimised TU: `and [esi],0 ; malloc(0x10) ; next = prev = node`.
// Identity: STLport 4.6 _list.h `_List_base(const allocator_type&)`; the 0x10-byte node is _List_node<pair<long,long> > (next, prev, two
//   longs); the binding table already binds this spelling here (witness the list<pair<long,long> > copy constructor 0x0053CB20), and
//   CList::SaveState 0x0053852B builds its local list<pair<long,long> > (CListState::Structure) through it. STL instances have no PDB
//   names (plain STLport spelling). Was the stand-in ?List_Sentinel_Init@@YIPAPAXPAPAXPAX1@Z (a free __fastcall model).
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST), as the landed _List_base<long> constructor 0x0042AB58.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
template std::_List_base<std::pair<long, long>, std::allocator<std::pair<long, long> > >::_List_base(const std::allocator<std::pair<long, long> >&);
