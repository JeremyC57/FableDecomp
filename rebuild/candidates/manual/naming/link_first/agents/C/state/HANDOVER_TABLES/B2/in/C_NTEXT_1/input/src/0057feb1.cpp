// std::_Rb_tree<void*, pair<void* const, float>, ..>::_M_lower_bound(key) const -- the first node whose key is not less
// Leaf: ?_M_lower_bound@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAXM@std@@@2@ABQAX@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FEB1, 37 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::_Rb_tree_node<std::pair<void *const, float> > * std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > >::_M_lower_bound(void *const &) const;
