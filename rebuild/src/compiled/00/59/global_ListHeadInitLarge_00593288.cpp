// std::_List_base<std::pair<NUISystem::CComponent*, NUISystem::CComponent*> >::_List_base(const allocator&) -- STLport list base constructor: null the node word, allocate the 0x10-byte
//   sentinel node (malloc) and link it to itself
// Leaf: ??0?$_List_base@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593288, 27 bytes, thiscall, `ret 4`, size-optimised TU: `and [esi],0 ; malloc(0x10) ; next = prev = node`.
// Identity (LF21; was the stand-in free function ?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z, shared with its twin 0x0059326D): STLport 4.6 _list.h
//   _List_base(const allocator_type&), library-descriptive spelling as the landed 0x0053C94A / 0x0042AB58. About fifteen byte-identical
//   bodies differ only in the element type, so the caller decides: the landed CTCInventory::OpenPCOptionsMenu 0x0058AF10 (call 0x0058D224,
//   its list<pair<NUISystem::CComponent*, NUISystem::CComponent*> > local; the row's header comment lists ctor / insert / dtor per list) binds this exact spelling here (curbind,
//   current sha), and its own pick-any copy is EQ. The node is 0x10 bytes: next, prev and the 8-byte pair. Symbol map: OPEN.
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST), explicitly instantiated; size-TU pragma after the includes (GOTCHAS F519-3).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
template std::_List_base<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent*, NUISystem::CComponent*> > >::_List_base(const std::allocator<std::pair<NUISystem::CComponent*, NUISystem::CComponent*> >&);
