// std::map<EClothingSuitPart, bool>: _Rb_tree::_M_lower_bound(const EClothingSuitPart& k) const -- the first node whose key is not less than k, else the header node
// Leaf: ?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BACEC, 37 bytes, size TU, thiscall `ret 4`. Called by map<EClothingSuitPart, bool>::operator[] 0x005BBC4E.
// STLport 4.6 _tree.h; the tree is CTCInventoryClothing's map of a bool per suit part, whose operator[] and _M_create_node 0x005BAF06 stand under their full names. No PDB lists this instance:
//   the name is the library's, as for the tree of longs 0x005BAC73.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_node<std::pair<const EClothingSuitPart, bool> >* std::_Rb_tree<EClothingSuitPart, std::pair<const EClothingSuitPart, bool>, std::_Select1st<std::pair<const EClothingSuitPart, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<const EClothingSuitPart, bool> > >::_M_lower_bound(const EClothingSuitPart&) const;
