// std::list<EHeroAbility>::push_back -- inserts before the end
// Leaf: ?push_back@?$list@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXABW4EHeroAbility@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8F50.
#pragma optimize("s", on)
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
template void std::list<EHeroAbility >::push_back(const EHeroAbility&);
