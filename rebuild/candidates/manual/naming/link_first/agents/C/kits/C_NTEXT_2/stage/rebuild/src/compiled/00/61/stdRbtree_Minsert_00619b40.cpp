// std::_Rb_tree<long, pair<const long, CRegion>, ..>::_M_insert(x, y, value, w) -- STLport 4.6 node insert of map<long, CRegion> (CTCInventoryMap::MapRegions)
// Leaf: ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCRegion@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCRegion@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJVCRegion@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619B40, 202 bytes, `ret 14h` (hidden iterator result, x, y, &value, w).
// Callees: malloc 0x00BFEA0E (0x6C bytes: key +0x10, the 0x58-byte CRegion +0x14), CRegion::CRegion(const CRegion&) 0x0051A900,
//   _Rb_global<bool>::_Rebalance 0x0042971D.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_EXTERNAL_COPY_PASS33
#include "stlport/fable_map.h"
#include "engine/CRegion.h"
typedef std::pair<const long, CRegion> Value;
template std::_Rb_tree_iterator<Value, std::_Nonconst_traits<Value> > std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> >::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const Value&, std::_Rb_tree_node_base*);
