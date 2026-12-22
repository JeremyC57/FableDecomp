// std::_Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, long>, ..>::~_Rb_tree() -- clear every node (out of line 0x00450E92), then free the header node
// Leaf: ??1?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451763, 23 bytes, thiscall; size TU
// Identity: ~CMeleeCombatAbilityDef 0x00458C66 binds this spelling; the member is Ego_r.pdb CHeroAbilityStatPackage::StatThresholds, map<EHeroTrainableStatType, long>.
//   The 5-byte jump 0x00453268 behind that map's constructor 0x0045324F is ~map, so the body is ~_Rb_tree (ruling RC1).
// Callees: _Rb_tree::clear 0x00450E92, free 0x00BFEA14. Form of the landed 0x004518E1.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/EHeroTrainableStatType.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<EHeroTrainableStatType, pair<const EHeroTrainableStatType, long>, _Select1st<pair<const EHeroTrainableStatType, long> >, less<EHeroTrainableStatType>, allocator<pair<const EHeroTrainableStatType, long> > >::~_Rb_tree();
} // namespace std
