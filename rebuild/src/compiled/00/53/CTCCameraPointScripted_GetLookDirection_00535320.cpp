// std::find(_Rb_tree_iterator first, _Rb_tree_iterator last, const value_type& value) -- STLport 4.6 _algobase.h over the iterator of
// set<NUISystem::CComponent*>, a container of CComponent: forward to __find with the iterator category
// Leaf: ??$find@U?$_Rb_tree_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@@std@@YI?AU?$_Rb_tree_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@0@U10@0ABQAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00535320, 31 bytes, __fastcall, `ret 8`; nothing in Fable.exe refers to it.
// Identity: its one callee is __find 0x00534F20, landed for this iterator and value.
// Pick-any: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z: every step is expanded here; the unused copy is compiled for speed, its home
//   0x004292C0 for size. The landed 0x005331A0 has the same copy (PK_DEBT.tsv).
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_STLP_FIND_INPUT_FORWARDER_EXPANDED
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem { class CComponent; }
typedef std::_Rb_tree_iterator<NUISystem::CComponent*, std::_Const_traits<NUISystem::CComponent*> > _Iterator;
template _Iterator FABLE_FASTCALL std::find<_Iterator, NUISystem::CComponent*>(_Iterator, _Iterator, NUISystem::CComponent* const&);
