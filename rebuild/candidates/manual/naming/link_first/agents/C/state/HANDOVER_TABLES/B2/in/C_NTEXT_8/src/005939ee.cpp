// std::list<NUISystem::CEditBox*>::push_back(const value_type& __x) -- STLport 4.6 stl/_list.h: `{ insert(end(), __x); }`, the insert out of line
// Leaf: ?push_back@?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAEXABQAVCEditBox@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005939EE, 26 bytes, thiscall, `ret 4`; size-optimised unit that keeps the frame pointer.
// Callee: list<NUISystem::CEditBox*>::insert(iterator, const value_type&) 0x005931B5 (landed).
// Form: as row 0x00493D16 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std {
typedef NUISystem::CEditBox* TItem;
template<> list<TItem>::iterator list<TItem>::insert(iterator position, const TItem& value);
template<> inline void list<TItem>::push_back(const TItem& value)
{
    insert(end(), value);
}
}

// Fidelity: scaffolding, not retail: taking the address makes the compiler emit the inline function.
namespace {
typedef std::list<std::TItem> TList;
typedef void (TList::*PushBack)(const std::TItem&);
PushBack PushAddress() { return &TList::push_back; }
}
