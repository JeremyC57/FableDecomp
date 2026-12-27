// std::_Rb_tree of map<unsigned __int64, CGroupMemberData>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Select1st@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@std@@QAE@ABU?$less@_K@1@ABV?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD487, 42 bytes, thiscall, `ret 8`, compiled for size.
// Type: called by map<unsigned __int64, CGroupMemberData>::map() 0x004E4082; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004DBB6D.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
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
template std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CGroupMemberData>, std::_Select1st<std::pair<const unsigned __int64, CGroupMemberData> >, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, CGroupMemberData> > >::_Rb_tree(
    const std::less<unsigned __int64>&, const std::allocator<std::pair<const unsigned __int64, CGroupMemberData> >&);
