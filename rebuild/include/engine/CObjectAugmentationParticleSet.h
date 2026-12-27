#ifndef FABLE_ENGINE_COBJECTAUGMENTATIONPARTICLESET_H
#define FABLE_ENGINE_COBJECTAUGMENTATIONPARTICLESET_H
#include "engine/CArray.h"
#include "engine/CDefString.h"
// Layout: complete original Ego_r/FableWin member records; native STLport containers are twelve bytes.
class CObjectAugmentationParticleSet{
public:
 CObjectAugmentationParticleSet(const CObjectAugmentationParticleSet & p0);
#ifdef FABLE_RETAIL_COBJECTAUGMENTATIONPARTICLESET_INLINE_CTOR
 // Opt-in (row 0x004E2612 CWeaponDef::CWeaponDef, which has it expanded): the default constructor; FableWin.pdb 0x01BA52BF.
 CObjectAugmentationParticleSet() : PeriodSecs(0.0f) {}
#else
 CObjectAugmentationParticleSet();
#endif
 float PeriodSecs;
 long ParticleEffect;
 long ParticleEffectToBlendTo;
 long AttackParticleEffect;
 long AttackParticleEffectToBlendTo;
 CArray<CDefString> StartPoint;
 CArray<CDefString> EndPoint;
 ~CObjectAugmentationParticleSet();
 CObjectAugmentationParticleSet & operator=(const CObjectAugmentationParticleSet & p0);
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CObjectAugmentationParticleSet)==44);
#endif
