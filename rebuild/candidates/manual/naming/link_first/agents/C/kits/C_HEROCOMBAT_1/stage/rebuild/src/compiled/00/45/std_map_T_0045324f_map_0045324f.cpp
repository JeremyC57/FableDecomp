// std::map<EHeroTrainableStatType, long>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EHeroTrainableStatType@@JU?$less@W4EHeroTrainableStatType@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045324F, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Member: CHeroAbilityStatPackage::StatThresholds; callers CHeroCombatDef 0x00458AA7 (HeavyWeapons +0x13C) and CMeleeCombatAbilityDef 0x00458C19 (StatsNeeded +0x68). The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb and Ego_d.pdb have the name too.
// Callee: the tree constructor 0x00451739.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
template std::map<EHeroTrainableStatType, long, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, long> > >::map();
