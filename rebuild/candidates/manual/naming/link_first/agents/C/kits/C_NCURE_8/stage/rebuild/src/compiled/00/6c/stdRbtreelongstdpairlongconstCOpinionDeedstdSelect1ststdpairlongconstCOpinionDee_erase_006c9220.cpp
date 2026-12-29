// Original STLport tree erase-by-key; OpinionDeedMap.
// Leaf: ?erase@?$_Rb_tree@JU?$pair@$$CBJPAVCOpinionDeed@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCOpinionDeed@@@std@@@2@@std@@QAEIABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C9220, 83 bytes, thiscall `ret 4`: STLport 4.6 _tree.c erase by key.
// Callees: equal_range 0x006C8350 (hidden pair result), std::__distance 0x006C51A0 (cdecl, the input-iterator loop), erase(first, last) 0x006C7DE0.
// Model: stlport/fable_map.h's own text, as the landed 0x00639590; erase(first, last) is only declared, its home is the address above.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0 is size code
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class COpinionDeed;
namespace std { template<> void _Rb_tree<long, pair<const long, COpinionDeed*>, _Select1st<pair<const long, COpinionDeed*> >, less<long>, allocator<pair<const long, COpinionDeed*> > >::erase(iterator, iterator); }   // 0x006C7DE0
template size_t std::_Rb_tree<long, std::pair<const long, COpinionDeed*>, std::_Select1st<std::pair<const long, COpinionDeed*> >, std::less<long>, std::allocator<std::pair<const long, COpinionDeed*> > >::erase(const long&);
