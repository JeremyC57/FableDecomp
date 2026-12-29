// std::list<std::pair<CCharString, CCharString>>::push_back(const value_type& __x) -- STLport 4.6 stl/_list.h: `{ insert(end(), __x); }`, the insert out of line
// Leaf: ?push_back@?$list@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V1@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593F00, 26 bytes, thiscall, `ret 4`; size-optimised unit that keeps the frame pointer.
// Callee: list<std::pair<CCharString, CCharString>>::insert(iterator, const value_type&) 0x00593ADE (landed).
// Form: as row 0x00493D16 (the same template function), shared headers.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, CCharString> CStringPair;
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std { template <> list<CStringPair >::iterator list<CStringPair >::insert(iterator position, CStringPair const& value); }   // declared only
template void std::list<CStringPair >::push_back(CStringPair const&);
