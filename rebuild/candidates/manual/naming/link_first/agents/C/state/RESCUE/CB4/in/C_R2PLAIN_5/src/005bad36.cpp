// Leaf: ?_M_upper_bound@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@ABEPAU?$_Rb_tree_node@W4EClothingSuitPart@@@2@ABW4EClothingSuitPart@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x004754C6 of the same function)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("", on)
#pragma optimize("s", on)
#include "engine/CCharStringLessExpanded.h"
enum EClothingSuitPart;
template std::_Rb_tree_node<EClothingSuitPart> * std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart>, std::less<EClothingSuitPart>, std::allocator<EClothingSuitPart> >::_M_upper_bound(EClothingSuitPart const&) const;
