// std::_List_base<EHeroAbility, std::allocator<EHeroAbility> >::clear() -- STLport 4.6 _list.c: free every node, then relink the sentinel to itself
// Leaf: ?clear@?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8197, thiscall; size TU
// Identity: its caller 0x005F8908 is ~_List_base<EHeroAbility>, the name the landed 0x005F1B10 binds.
// Model: explicit instantiation of the shared header.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
template void std::_List_base<EHeroAbility, std::allocator<EHeroAbility> >::clear();
