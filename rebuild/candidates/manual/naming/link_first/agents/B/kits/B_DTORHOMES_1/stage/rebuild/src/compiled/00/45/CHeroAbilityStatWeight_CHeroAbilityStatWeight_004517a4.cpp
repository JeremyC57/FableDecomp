// std::_Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, float>, ..>::~_Rb_tree() -- clear every node (out of line 0x00450EDF), then free the header node
// Leaf: ??1?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004517A4, 23 bytes, thiscall; size TU
// Identity: the seven calls of ~CHeroCombatDef 0x00458B9D destroy its CHeroAbilityStatWeight members, whose one member is Ego_r.pdb map<EHeroTrainableStatType, float> StatWeights.
//   The 5-byte jump 0x00453286 behind that map's constructor 0x0045326D is ~map, so the body is ~_Rb_tree (ruling RC1).
// Callees: _Rb_tree::clear 0x00450EDF, free 0x00BFEA14. Form of the landed 0x004518E1.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/EHeroTrainableStatType.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, float>, _Select1st<pair<const EHeroTrainableStatType, float> >, less<EHeroTrainableStatType>, allocator<pair<const EHeroTrainableStatType, float> > >::~_Rb_tree();
} // namespace std
