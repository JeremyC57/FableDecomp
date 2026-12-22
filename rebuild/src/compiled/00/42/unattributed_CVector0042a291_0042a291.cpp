// std::find<list<NUISystem::CComponent*>::iterator, NUISystem::CComponent*>(first, last, val) -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@@std@@YI?AU?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@0@U10@0ABQAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A291; size-optimised TU with a frame pointer.
// Name: its caller NUISystem::CManager::Action 0x0041E6D3 binds this address with it. Callee: __find 0x00429418.
#include "stlport/fable_containers.h"
#pragma optimize("y", off)              // after the include (GOTCHAS F519-3); frame pointer kept in this TU
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }

namespace std {
template <class InputIter, class T>
InputIter __fastcall __find(InputIter first, InputIter last, const T& val, const input_iterator_tag&);   // 0x00429418

template <class InputIter, class T>
InputIter __fastcall find(InputIter first, InputIter last, const T& val)
{
    return __find(first, last, val, bidirectional_iterator_tag());   // the category of a list iterator
}
}
typedef std::list<NUISystem::CComponent*>::iterator CListIterator;
template CListIterator __fastcall std::find(CListIterator, CListIterator, NUISystem::CComponent* const&);
