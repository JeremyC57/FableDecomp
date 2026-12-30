// std::list<const CThingAICreature*>::push_back(const CThingAICreature* const& x) -- insert(end(), x)
// Leaf: ?push_back@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXABQBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005805C9, 26 bytes; size-optimised frame-pointer TU.
// Identity: STLport 4.6 _list.h; calls list<const CThingAICreature*>::insert 0x0057FE01; its one caller is CTCHeroStats::GetWivesInMarriageState 0x0057AE53.
#include <new>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
class CThingAICreature;
namespace std { template <> list<const CThingAICreature*>::iterator list<const CThingAICreature*>::insert(iterator, const CThingAICreature* const&); }   // 0x0057FE01, declared: no copy of it here
template void std::list<const CThingAICreature*>::push_back(const CThingAICreature* const&);
