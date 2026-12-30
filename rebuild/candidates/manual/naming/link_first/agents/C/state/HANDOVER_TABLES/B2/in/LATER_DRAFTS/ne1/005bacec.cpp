// std::_Rb_tree<EClothingSuitPart, pair<const EClothingSuitPart, bool>, ...>::_M_lower_bound(const EClothingSuitPart& k) const -- STLport 4.6 _tree.h: the first node whose key is not less than k
// Leaf: ?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@ABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BACEC, thiscall, `ret 4`; size TU
// Identity: called by std::map<EClothingSuitPart, bool>::operator[] 0x005BBC4E, which the node's key (int-sized enum at +0x10) and the byte value fit.
// Shape: the shared STLport 4.6 body (stlport/fable_containers.h), explicitly instantiated on the real types.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
#pragma optimize("s", on)
namespace std {
template _Rb_tree_node<pair<const EClothingSuitPart, bool> >* _Rb_tree<EClothingSuitPart, pair<const EClothingSuitPart, bool>, _Select1st<pair<const EClothingSuitPart, bool> >, less<EClothingSuitPart>, allocator<pair<const EClothingSuitPart, bool> > >::_M_lower_bound(const EClothingSuitPart&) const;
}
