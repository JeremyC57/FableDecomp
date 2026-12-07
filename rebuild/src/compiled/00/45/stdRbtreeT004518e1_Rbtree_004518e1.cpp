// std::_Rb_tree<unsigned long, pair<const unsigned long, long>, _Select1st<..>, less<unsigned long>, allocator<..> >::~_Rb_tree() -- clear
//   every node (out-of-line _Rb_tree::clear 0x00451046), then free the header node: the destructor of the map<unsigned long, long> members
//   (CTCInventoryStats::CreaturesKilled +0x134, ~CTCInventoryStats 0x005CD2FE; CSpecialEffectsStringMap::ContainmentMap, CSpecialEffectsDef
//   +0x28, whose ??_G 0x00454647 and Transfer 0x0045C8D3 also call it; all three are map<unsigned long, long> in Ego_r.pdb).
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004518E1, 23 bytes: `push esi ; mov esi,ecx ; call 0x00451046 ; mov esi,[esi] ; test esi,esi ; je ;
//   push esi ; call free ; pop ecx` (size-optimised TU).
// Respell (agent DEF45, 2026-12-07, the 0x005CD2FE destructor): the 0x00579616 recipe on stlport/fable_map.h (clear declared only,
//   FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE); was the descriptive placeholder std::_Rb_tree_T_004518e1. The key / value types are settled by
//   the three callers' Ego_r.pdb member types (template structure; no PDB carries this tree destructor). The clear() it calls is the
//   spelling the landed 0x005D8561 already binds at 0x00451046.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<unsigned long, pair<unsigned long const, long>, _Select1st<pair<unsigned long const, long> >, less<unsigned long>, allocator<pair<unsigned long const, long> > >::~_Rb_tree();
} // namespace std
