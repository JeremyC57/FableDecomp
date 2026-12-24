// std::map<CComponent*, std::pair<long, long>>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B2706, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Members: CTCInventoryTrade::ItemsToBuy +0x144 and ItemsToSell +0x150; caller 0x0059EB0C. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x005B20F5.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
template std::map<NUISystem::CComponent*, std::pair<long, long>, std::less<NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, std::pair<long, long> > > >::map();
