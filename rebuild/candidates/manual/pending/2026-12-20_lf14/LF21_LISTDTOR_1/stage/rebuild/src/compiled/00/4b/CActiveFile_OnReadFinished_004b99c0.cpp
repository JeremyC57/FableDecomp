// std::_List_base<std::pair<CCharString, unsigned long>, std::allocator<...> >::~_List_base() -- STLport 4.6 _list.h `~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }`:
//   the out-of-line clear 0x004B8B70, then the sentinel node freed (free 0x00BFEA14)
// Leaf: ??1?$_List_base@U?$pair@VCCharString@@K@std@@V?$allocator@U?$pair@VCCharString@@K@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B99C0, 25-byte shape, speed TU; unreferenced.
// Identity (LF21, LF21_LISTDTOR_1; EXTRA_RULES "~list / ~_List_base twins" with the LF21 order amendment): the element type is the proven
//   callee's: 0x004B8B70 is STLport _List_base<std::pair<CCharString, unsigned long>>::clear (landed; GEN3 AGENT_ROWS callee_fixes_T). A twin scan over every rel32 call to it
//   finds exactly two bodies with the same bytes but the call displacements, 0x004B99C0 and 0x004BA460: ~_List_base<T> and the list's own ~list<T>
//   (the base destructor inlined), byte-identical. Order (ruling): lower = ~_List_base, higher = ~list, fixed by the one caller-bound pair
//   (0x006C2CE0 / 0x006C2D20, CLevelLoader::ObjectList). Best-evidence name (descriptive_names.tsv line, basis one-source:callee-list).
// Was a stand-in over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

template std::_List_base<std::pair<CCharString, unsigned long>, std::allocator<std::pair<CCharString, unsigned long> > >::~_List_base();
