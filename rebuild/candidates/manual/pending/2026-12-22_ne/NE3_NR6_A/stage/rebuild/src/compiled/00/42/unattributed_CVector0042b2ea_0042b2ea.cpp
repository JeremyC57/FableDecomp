// std::find<list<long>::iterator, long>(first, last, val) -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@JU?$_Nonconst_traits@J@std@@@std@@J@std@@YI?AU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@0@U10@0ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B2EA; size-optimised TU with a frame pointer.
// Name: its only caller is CManager::RemoveThingActionParam 0x0041D8A8 (list<long> ThingActionParams). Callee: __find 0x0042A77F.
#include "stlport/fable_containers.h"
#pragma optimize("y", off)              // after the include (GOTCHAS F519-3); frame pointer kept in this TU
#pragma optimize("s", on)

namespace std {
template <class InputIter, class T>
InputIter __fastcall __find(InputIter first, InputIter last, const T& val, const input_iterator_tag&);   // 0x0042A77F

template <class InputIter, class T>
InputIter __fastcall find(InputIter first, InputIter last, const T& val)
{
    return __find(first, last, val, bidirectional_iterator_tag());   // the category of a list iterator
}
}
typedef std::list<long>::iterator CListIterator;
template CListIterator __fastcall std::find(CListIterator, CListIterator, long const&);
