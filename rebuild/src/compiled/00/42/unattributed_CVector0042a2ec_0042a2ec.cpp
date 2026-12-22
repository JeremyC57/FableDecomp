// std::find<list<NUISystem::CActionParam*>::iterator, NUISystem::CActionParam*>(first, last, val) -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@std@@PAVCActionParam@NUISystem@@@std@@YI?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@0@U10@0ABQAVCActionParam@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A2EC; size-optimised TU with a frame pointer.
// Name: its only caller is CManager::RemoveUIActionParam 0x0041D1C8 (list<CActionParam*> UIActionParams). Callee: __find 0x004294AC.
#include "stlport/fable_containers.h"
#pragma optimize("y", off)              // after the include (GOTCHAS F519-3); frame pointer kept in this TU
#pragma optimize("s", on)
namespace NUISystem { class CActionParam; }

namespace std {
template <class InputIter, class T>
InputIter __fastcall __find(InputIter first, InputIter last, const T& val, const input_iterator_tag&);   // 0x004294AC

template <class InputIter, class T>
InputIter __fastcall find(InputIter first, InputIter last, const T& val)
{
    return __find(first, last, val, bidirectional_iterator_tag());   // the category of a list iterator
}
}
typedef std::list<NUISystem::CActionParam*>::iterator CListIterator;
template CListIterator __fastcall std::find(CListIterator, CListIterator, NUISystem::CActionParam* const&);
