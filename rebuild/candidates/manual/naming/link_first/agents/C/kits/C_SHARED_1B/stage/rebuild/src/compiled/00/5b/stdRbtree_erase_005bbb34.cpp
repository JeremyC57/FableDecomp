// std::_Rb_tree::erase(const key_type& key) of set<EClothingSuitPart> -- STLport 4.6 _tree.h: count the equal_range with distance, erase it, return the count
// Leaf: ?erase@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@QAEIABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BBB34, 73 bytes, thiscall, `ret 4`; size-optimised unit with a frame pointer.
// Identity: it calls equal_range 0x005BB5C5 and erase(iterator, iterator) 0x005BB102 of this container.
// Callees: those two and __distance 0x005BA9F9, __cdecl, whose body the object holds too.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
enum EClothingSuitPart;
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
template size_t std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart >, std::less<EClothingSuitPart>, std::allocator<EClothingSuitPart > >::erase(const EClothingSuitPart&);
