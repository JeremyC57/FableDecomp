// std::_Rb_tree::erase(const key_type& key) of map<void*, float> -- STLport 4.6 _tree.h: count the equal_range with distance, erase it, return the count
// Leaf: ?erase@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAEIABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0058119B, 73 bytes, thiscall, `ret 4`; size-optimised unit with a frame pointer.
// Identity: it calls equal_range 0x00580B2F and erase(iterator, iterator) 0x00580658 of this container.
// Callees: those two and __distance 0x0057F906, __cdecl, whose body the object holds too.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
template size_t std::_Rb_tree<void*, std::pair<void* const, float>, std::_Select1st<std::pair<void* const, float> >, std::less<void*>, std::allocator<std::pair<void* const, float> > >::erase(void* const&);
