// std::map<unsigned __int64, CGroupMemberData>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@_KVCGroupMemberData@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4082, 25 bytes, thiscall, plain `ret`, compiled for size (both empty temporaries share the byte [ebp-1]; returns this).
// Type: CTCCreatureGroup::Members (Ego_r.pdb); the only caller is that class's constructor 0x004E5C2F.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`.
// Callee: the tree constructor 0x004DD487.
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
template std::map<unsigned __int64, CGroupMemberData, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, CGroupMemberData> > >::map();
