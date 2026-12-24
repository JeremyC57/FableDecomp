#ifndef FABLE_ENGINE_CBLENDEDPARTICLEEFFECTSET_H
#define FABLE_ENGINE_CBLENDEDPARTICLEEFFECTSET_H
#include "rebuild_abi.h"
// CBlendedParticleEffectSet: the value of CMaterialDef::BlendedSwordHitEffects (engine/CMaterialDef.h declares the class only).
// Members, order and spelling from Ego_r.pdb (struct_layouts_egor.tsv, 16 bytes); retail has the same size (map node 0x24 = 0x14 + 16).
class CBlendedParticleEffectSet {
public:
    long Particle1Index;                                                 // +0x00
    float Particle1Value;                                                // +0x04
    long Particle2Index;                                                 // +0x08
    float Particle2Value;                                                // +0x0c
};
FABLE_STATIC_ASSERT(sizeof(CBlendedParticleEffectSet) == 16);
#endif
