// std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, _Identity, ..>::_M_lower_bound(key) const -- the first node whose key is not less
// Leaf: ?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@ABEPAU?$_Rb_tree_node@W4EClothingSuitPart@@@2@ABW4EClothingSuitPart@@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BAD11, 37 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types. The tree is a set<EClothingSuitPart>.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
enum EClothingSuitPart;
#pragma optimize("s", on)
template std::_Rb_tree_node<EClothingSuitPart> * std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart>, std::less<EClothingSuitPart>, std::allocator<EClothingSuitPart> >::_M_lower_bound(EClothingSuitPart const &) const;
