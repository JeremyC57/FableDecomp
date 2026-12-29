// std::list<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>>::push_back(const value_type& __x) -- STLport 4.6 stl/_list.h: `{ insert(end(), __x); }`, the insert out of line
// Leaf: ?push_back@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAEXABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593F1F, 26 bytes, thiscall, `ret 4`; size-optimised unit that keeps the frame pointer.
// Callee: list<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>>::insert(iterator, const value_type&) 0x00593B1A (landed).
// Form: as row 0x00493D16 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std {
typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> TItem;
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
