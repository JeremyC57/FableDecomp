// std::_Rb_tree_base of map<unsigned __int64, CGroupMemberData>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocates the header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CB_KVCGroupMemberData@@@std@@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBB6D, thiscall, `ret 4`, compiled for size (`and dword ptr [esi],0 ; push 30h ; call malloc`).
// Type: called by the tree constructor 0x004DD487. The node is 0x30 bytes: 0x10 for the links, 0x20 for the pair (8 for the key, 20 for the member data, 4 for its alignment).
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
template std::_Rb_tree_base<std::pair<const unsigned __int64, CGroupMemberData>, std::allocator<std::pair<const unsigned __int64, CGroupMemberData> > >::_Rb_tree_base(
    const std::allocator<std::pair<const unsigned __int64, CGroupMemberData> >&);
