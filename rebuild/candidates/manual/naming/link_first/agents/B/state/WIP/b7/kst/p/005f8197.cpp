// std::_List_base<EHeroAbility>::clear() -- free every node, relink the sentinel to itself
// Leaf: ?clear@?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8197, thiscall; size-optimised TU. STLport 4.6 _list.c.
// Name (descriptive by library): the only caller is ~_List_base<EHeroAbility> 0x005F8908, bound under that name by 0x005EEFF2 and 0x005F1B10.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template void std::_List_base<EHeroAbility, std::allocator<EHeroAbility> >::clear();
