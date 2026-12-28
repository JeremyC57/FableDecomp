// std::_Rb_tree::erase(const key_type& key) of map<unsigned long, long> -- STLport 4.6 _tree.h: count the equal_range with distance, erase it, return the count
// Leaf: ?erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEIABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D8730, 73 bytes, thiscall, `ret 4`; size-optimised unit with a frame pointer.
// Identity: it calls equal_range 0x005D8676 and erase(iterator, iterator) 0x005D8561 of this container.
// Callees: those two and __distance 0x005D8218, __cdecl, whose body the object holds too.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
template size_t std::_Rb_tree<unsigned long, std::pair<const unsigned long, long>, std::_Select1st<std::pair<const unsigned long, long> >, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, long> > >::erase(const unsigned long&);
