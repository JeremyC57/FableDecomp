// std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CGroupMemberData>, std::_Select1st<std::pair<unsigned __int64 const, CGroupMemberData> >, std::less<unsigned __int64>, ..>::erase(iterator position) -- STLport 4.6 erase of one node: unlink and rebalance, destroy the value, free the node, --count
// Leaf: ?erase@?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Select1st@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008131B0, 66 bytes, thiscall, `ret 4` (the iterator by value). No code of Fable.exe calls it.
// Identity (best evidence): it stands beside CTCCreatureGroup::RemoveMember 0x00813100 and _M_lower_bound 0x00813200 of the tree of CTCCreatureGroup::Members,
//   map<unsigned __int64, CGroupMemberData>, the only map with an 8-byte key and a pointer at +0x18 there. It is the one single-node erase of that tree; the
//   range erase 0x00813460 expands it. Was the stand-in ?Erase_CRetailTree_008131b0@CRetailTree_008131b0@@QAEKPAUSNode@1@@Z.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (cdecl), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PMember, the value at +0x18), free 0x00BFEA14.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_GROUP_MEMBER_TREE_CLEAR_SIZE_OWNER
#define FABLE_RETAIL_STLP_GROUP_MEMBER_DESTROY_SIZE_OWNER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CGroupMemberData>, std::_Select1st<std::pair<unsigned __int64 const, CGroupMemberData> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CGroupMemberData> > >::erase(iterator);
