// std::__find(set<NUISystem::EEvent>::iterator, .., const NUISystem::EEvent&, const input_iterator_tag&) -- STLport 4.6 _algobase.c: the first node with the value, else last
// Leaf: ??$__find@U?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@std@@W4EEvent@NUISystem@@@std@@YI?AU?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@0@U10@0ABW4EEvent@NUISystem@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052DEC0, 95 bytes, __fastcall, `ret 0Ch`.
// Identity: called by CObserver::IsObservingEvent 0x0052D900 and IgnoreEvent 0x0052D940, CHoverable::IgnoreEvent 0x0055BD50 and by find 0x0052E0A0, all over CObserver::EventsToObserve,
//    a set<EEvent> (Ego_r.pdb, FableWin.pdb); the iterator of an STLport set is the const one of its tree.
// Pick-any: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z: every step is expanded here; the unused copy is compiled for speed, its home
//   0x004292C0 for size. The landed 0x005331A0 has the same copy (PK_DEBT.tsv).
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_STLP_FIND_INPUT_FORWARDER_EXPANDED
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem { enum EEvent; }
typedef std::set<NUISystem::EEvent>::iterator _Iterator;
template _Iterator FABLE_FASTCALL std::__find<_Iterator, NUISystem::EEvent>(_Iterator, _Iterator, const NUISystem::EEvent&, const std::input_iterator_tag&);
