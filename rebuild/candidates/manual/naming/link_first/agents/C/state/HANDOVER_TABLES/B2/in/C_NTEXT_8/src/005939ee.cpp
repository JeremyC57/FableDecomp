// std::list<NUISystem::CEditBox*>::push_back(const value_type& __x) -- STLport 4.6 stl/_list.h: `{ insert(end(), __x); }`, the insert out of line
// Leaf: ?push_back@?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAEXABQAVCEditBox@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005939EE, 26 bytes, thiscall, `ret 4`; size-optimised unit that keeps the frame pointer.
// Callee: list<NUISystem::CEditBox*>::insert(iterator, const value_type&) 0x005931B5 (landed).
// Form: as row 0x00493D16 (the same template function), shared headers.
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std { template <> list<NUISystem::CEditBox* >::iterator list<NUISystem::CEditBox* >::insert(iterator position, NUISystem::CEditBox* const& value); }   // declared only
template void std::list<NUISystem::CEditBox* >::push_back(NUISystem::CEditBox* const&);
