// std::_Rb_tree<long, pair<long const, CBlendedParticleEffectSet>, _Select1st<..>, less<long>, allocator<..> >::~_Rb_tree() -- clear (out of line 0x00450FAC), then free the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045185F, 23 bytes, thiscall; size TU
// Identity: CMaterialDef::BlendedSwordHitEffects (+0x8C, call 0x00455D4D), map<long, CBlendedParticleEffectSet> in Ego_r.pdb. The 5-byte jump to this address behind the map constructor is ~map (ruling RC1), so the body is ~_Rb_tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
class CBlendedParticleEffectSet { public: long Particle1Index; float Particle1Value; long Particle2Index; float Particle2Value; };   // Ego_r.pdb (no engine header)
namespace std {
template _Rb_tree<long, pair<long const, CBlendedParticleEffectSet>, _Select1st<pair<long const, CBlendedParticleEffectSet> >, less<long>, allocator<pair<long const, CBlendedParticleEffectSet> > >::~_Rb_tree();
} // namespace std
