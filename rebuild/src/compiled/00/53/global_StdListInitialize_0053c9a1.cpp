// std::_List_base<NUISystem::CList*, std::allocator<NUISystem::CList*> >::_List_base(const allocator&) -- STLport list base constructor: null the
//   node word, allocate the 0xC-byte sentinel node (malloc 0x00BFEA0E), link it to itself.
// Leaf: ??0?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCList@NUISystem@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C9A1, 27 bytes, thiscall, `ret 4`, size-optimised TU: `and [esi],0 ; malloc(0xC) ; next = prev = node`.
// Identity (LF21, GEN3 AGENT_ROWS; best-evidence name): the 0xC node holds a 4-byte element, and the same-compiland run around it is list<NUISystem::CList*>
//   (0x0053C7B9 erase, 0x0053C7D9 pop_front, 0x0053C879 _M_create_node, 0x0053C97C insert, 0x0053C9BC ~list, 0x0053CA3C push_front, all landed),
//   with the list<pair<long,long> > base constructor / destructor pair 0x0053C94A / 0x0053C965 the only other type there. Its one caller, 0x0053CA2A
//   (`push [esp+8] ; call 0x0053C9A1`), is the list's own constructor, emitted next to 0x0053CA13 (list<pair<long,long> > over 0x0053C94A). No
//   binder and no PDB name set holds STLport instance names: descriptive_names.tsv line, basis one-source:sandwich.
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST), the landed 0x0053C94A form; size-TU pragma after the includes (GOTCHAS F519-3).
// Was the stand-in free function ?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z (group-1 collision).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CList; }
#pragma optimize("s", on)
template std::_List_base<NUISystem::CList*, std::allocator<NUISystem::CList*> >::_List_base(const std::allocator<NUISystem::CList*>&);
