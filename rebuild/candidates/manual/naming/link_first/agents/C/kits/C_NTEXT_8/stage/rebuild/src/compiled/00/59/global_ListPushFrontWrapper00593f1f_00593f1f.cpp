// std::list<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>>::push_back(const value_type& __x) -- STLport 4.6 stl/_list.h: `{ insert(end(), __x); }`, the insert out of line
// Leaf: ?push_back@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAEXABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593F1F, 26 bytes, thiscall, `ret 4`; size-optimised unit that keeps the frame pointer.
// Callee: list<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>>::insert(iterator, const value_type&) 0x00593B1A (landed).
// Form: as row 0x00493D16 (the same template function), shared headers.
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> CComponentPair;
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std { template <> list<CComponentPair >::iterator list<CComponentPair >::insert(iterator position, CComponentPair const& value); }   // declared only
template void std::list<CComponentPair >::push_back(CComponentPair const&);
