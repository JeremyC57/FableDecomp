// std::__find(first, last, val, const input_iterator_tag&) for std::list<NUISystem::CList*>::iterator -- STLport 4.6 _algobase.c linear search
// Leaf: ??$__find@U?$_List_iterator@PAVCList@NUISystem@@U?$_Nonconst_traits@PAVCList@NUISystem@@@std@@@std@@PAVCList@NUISystem@@@std@@YI?AU?$_List_iterator@PAVCList@NUISystem@@U?$_Nonconst_traits@PAVCList@NUISystem@@@std@@@0@U10@0ABQAVCList@NUISystem@@ABUinput_iterator_tag@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00535F38, 34 bytes, __fastcall (hidden result in ecx, &val in edx, first / last / tag on the stack,
//   `ret 0Ch`); size TU (`cmp esi,[esp+0Ch]`).
// Identity (name fix): its only reference is the call at 0x0053C8EC inside std::find 0x0053C8D0, whose only callers are
//   NUISystem::CList::Die 0x00536A8D and ~CList 0x0053B85E, both searching NUISystem::CList::GPreviousSelected
//   (std::list<NUISystem::CList*>). Byte-identical bodies 0x00429418 / 0x004294AC / 0x0042A77F are other pointer-list instantiations
//   at their own addresses (the list<CComponent*> one keeps the CComponent* spelling).
// Was: the CComponent* instantiation (catalogued element type), the self of three other rows.
// Model: the shared STLport __find (FABLE_RETAIL_STLP_FIND_INPUT) by explicit instantiation.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem { class CList; }
template std::list<NUISystem::CList*>::iterator FABLE_FASTCALL std::__find(std::list<NUISystem::CList*>::iterator,
    std::list<NUISystem::CList*>::iterator, NUISystem::CList* const&, const std::input_iterator_tag&);
