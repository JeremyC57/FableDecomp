// std::_List_base<std::pair<CCharString, CCharString> >::clear() -- destroy and free every node, relink the sentinel to itself
// Leaf: ?clear@?$_List_base@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593764, 49 bytes, thiscall; size-optimised TU. STLport 4.6 _list.c.
// Name: bound under this spelling by the landed ~_List_base of the same list 0x00593B03. Callees: ~pair 0x00591F62 (out of line), free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#pragma optimize("s", on)

template void std::_List_base<std::pair<CCharString, CCharString>, std::allocator<std::pair<CCharString, CCharString> > >::clear();
