// std::_Rb_tree::erase(const key_type& key) of map<NUISystem::CComponent*, std::pair<long, long> > -- STLport 4.6 _tree.h: count the equal_range with distance, erase it, return the count
// Leaf: ?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEIABQAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B2779, 73 bytes, thiscall, `ret 4`; size-optimised unit with a frame pointer.
// Identity: it calls equal_range 0x005B2263 and erase(iterator, iterator) 0x005B220B of this container.
// Callees: those two and __distance 0x005B1AFD, __cdecl, whose body the object holds too.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
template size_t std::_Rb_tree<NUISystem::CComponent*, std::pair<NUISystem::CComponent* const, std::pair<long, long> >, std::_Select1st<std::pair<NUISystem::CComponent* const, std::pair<long, long> > >, std::less<NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, std::pair<long, long> > > >::erase(NUISystem::CComponent* const&);
