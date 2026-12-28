// std::find(_Rb_tree_iterator first, _Rb_tree_iterator last, const value_type& value) -- STLport 4.6 _algobase.h over the iterator of
// set<NUISystem::EEvent>, a container of CObserver: forward to __find with the iterator category
// Leaf: ??$find@U?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@std@@W4EEvent@NUISystem@@@std@@YI?AU?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@0@U10@0ABW4EEvent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052E0A0, 31 bytes, __fastcall, `ret 8`; nothing in Fable.exe refers to it.
// Identity: its one callee is __find 0x0052DEC0, landed for this iterator and value.
// Pick-any: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z: every step is expanded here; the unused copy is compiled for speed, its home
//   0x004292C0 for size. The landed 0x005331A0 has the same copy (PK_DEBT.tsv).
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_STLP_FIND_INPUT_FORWARDER_EXPANDED
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem { enum EEvent; }
typedef std::_Rb_tree_iterator<NUISystem::EEvent, std::_Const_traits<NUISystem::EEvent> > _Iterator;
template _Iterator FABLE_FASTCALL std::find<_Iterator, NUISystem::EEvent>(_Iterator, _Iterator, const NUISystem::EEvent&);
