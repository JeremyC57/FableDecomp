// std::map<EHeroTrainableStatType, float>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EHeroTrainableStatType@@MU?$less@W4EHeroTrainableStatType@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045326D, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Member: CHeroAbilityStatWeight::StatWeights; caller CHeroCombatDef 0x00458AA7, seven weightings from +0x54 to +0xF8. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb and Ego_d.pdb have the name too.
// Callee: the tree constructor 0x0045177A.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
template std::map<EHeroTrainableStatType, float, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, float> > >::map();
