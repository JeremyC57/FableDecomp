// std::_Rb_tree<long, std::pair<const long, CEnginePrimitiveHandle>, ...>::_Rb_tree(const less&, const allocator&) -- STLport 4.6 _tree.h constructor: the header node by the base constructor, node count 0, then _M_empty_initialize
// Leaf: ??0?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD170, `ret 8`, size-optimised unit.
// Identity: called by map<long, CEnginePrimitiveHandle>::map() 0x004E76DF, a proven name (kit NE3_STL_1).
// Form of the landed 0x004DD19A and 0x004518B7. Was a stand-in with a local node struct.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_map.h"
#include "engine/CEnginePrimitiveHandle.h"
typedef std::pair<const long, CEnginePrimitiveHandle> TreeEntry;
typedef std::_Rb_tree<long, TreeEntry, std::_Select1st<TreeEntry>, std::less<long>, std::allocator<TreeEntry> > Tree;
template std::_Rb_tree<long, TreeEntry, std::_Select1st<TreeEntry>, std::less<long>, std::allocator<TreeEntry> >::_Rb_tree(const std::less<long>&, const std::allocator<TreeEntry>&);
