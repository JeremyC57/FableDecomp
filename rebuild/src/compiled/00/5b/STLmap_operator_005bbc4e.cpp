// std::map<EClothingSuitPart, bool>::operator[](const EClothingSuitPart& k) -- lower_bound; insert (k, false) in front of it when the key is absent; return the flag
// Leaf: ??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEAA_NABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BBC4E, 69 bytes, size TU, frame pointer, thiscall `ret 4`. Called by CTCInventoryClothing::ConstructScreen 0x005B76D1 (four times).
// Callees: _Rb_tree::_M_lower_bound 0x005BACEC, map::insert(iterator, const value_type&) 0x005BBB7D (which goes on to the hinted insert_unique 0x005BB85A).
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- as for 0x005BAF06: the copy of _M_create_node in this object has retail's 34 bytes only with it. At this limit the compiler would expand
//   map::insert here too; retail calls it (0x005BBC83 -> 0x005BBB7D), so that one member of this one map stays out of line.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

namespace std {
template<>
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline map<EClothingSuitPart, bool>::iterator map<EClothingSuitPart, bool>::insert(iterator position, const value_type& value)
{
    return _M_t.insert_unique(position, value);
}
}
template bool& std::map<EClothingSuitPart, bool>::operator[](const EClothingSuitPart&);
