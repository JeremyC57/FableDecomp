// std::_Rb_tree::_M_lower_bound of map<long, CEnginePrimitiveHandle> @ 0x005BAC98
// Leaf: ?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@ABJ@Z
// __fastcall lower_bound-style walk over an STL red-black tree keyed by int.
// this (ecx) -> tree; [this] -> head/nil node; head->child[+4] = root.
// Node: +0x8 = left, +0xc = right, +0x10 = int key.
// arg: const int* pKey (dereferenced once), passed on stack (ret 4).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00593375 of the same function)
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
