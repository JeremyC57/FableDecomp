// std::_Rb_tree<long, pair<const long, CEnginePrimitiveHandle>, ..>::_M_lower_bound(key) const -- the first node whose key is not less
// Leaf: ?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@ABJ@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BAC98, 37 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::_Rb_tree_node<std::pair<long const, CEnginePrimitiveHandle> > * std::_Rb_tree<long, std::pair<long const, CEnginePrimitiveHandle>, std::_Select1st<std::pair<long const, CEnginePrimitiveHandle> >, std::less<long>, std::allocator<std::pair<long const, CEnginePrimitiveHandle> > >::_M_lower_bound(long const&) const;
