// Leaf: ?_M_create_node@?$list@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@IAEPAU?$_List_node@U?$pair@VCCharString@@V1@@std@@@2@ABU?$pair@VCCharString@@V1@@2@@Z
// protected: struct std::_List_node<struct std::pair<class CCharString, class CCharString>> * __thiscall std::list<struct std::pair<class CCharString, class CCharString>, class std::allocator<struct std::pair<class CCharString, class CCharString>>>::_M_create_node(struct std::pair<class CCharString, class CCharString> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059330E.
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::_List_node<std::pair<CCharString, CCharString> > * std::list<std::pair<CCharString, CCharString>, std::allocator<std::pair<CCharString, CCharString> > >::_M_create_node(std::pair<CCharString, CCharString> const &);
