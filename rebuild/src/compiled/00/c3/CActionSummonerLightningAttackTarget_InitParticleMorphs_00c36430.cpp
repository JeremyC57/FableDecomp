// CActionSummonerLightningAttackTarget::InitParticleMorphs(const C3DVector& factors) -- updates the +0x4C ambient cube's level by 1000 / the morph definition's rate, interpolates the cube level at factors over the thing's +0xC8 time, then activates the action
// Leaf: ?InitParticleMorphs@CActionSummonerLightningAttackTarget@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36430, length 71 bytes, `ret 4`.
// NFB11 run ambcube (acctB_b12b11 line 3): 0x00C461E0 is no Init(long, void*). Its body (B's draft, pending/2026-12-08_b_authoring/00c461e0)
//   reads a C3DVector& (X/Y/Z at +0/+4/+8) and a float and lerps the eight apex distances; retail here pushes the float at thing+0xC8 then
//   this function's own stack argument (`mov ecx,[esp+0xc]; push eax; push ecx`), so the argument is that const C3DVector&. No original
//   name for 0x00C461E0 in Ego_r / FableWin / Ego_d carved names / FSE manifest / engine_api / thirdparty / sdk: B's descriptive
//   ?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z (shared engine/CAmbientCube.h), listed in DESCRIPTIVE_NAMES.
// Callees: CAmbientCube::UpdateLevel @ 0x00C45980 (float), CAmbientCube::InterpolateLevel @ 0x00C461E0 (const C3DVector&, float),
//   OnActivate @ 0x00C36340.
// Shape: `fld [__real@1000.0] ; fdiv [rate]` is 1000.0f / rate, spilled into the argument slot (`push ecx`, `fstp [esp]`); the chain
//   this->owner->thing->def->morphDef->+0x70 is walked once, &cube (+0x4C) is kept in edi across the calls.
// The outer class keeps the landed local model: the PDB NTCScriptedControl::CActionSummonerLightningAttackTarget (Ego_r TPI 0x2246C,
//   140 bytes, vftable at +0) does not fit this layout (+0 is an owner pointer, an ambient cube at +0x4C); FLAGS F-NFB11-3.
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#include "engine/C3DVector.h"
#include "engine/CAmbientCube.h"

struct CParticleMorphDef {
    unsigned char _pad[0x70];
    float         m_rate;                               // +0x70
};

struct CThingDef {
    void*              _unused;
    CParticleMorphDef* m_pMorphDef;                     // +0x04
};

// Layout model of the object at owner+0 (descriptive; not engine CThing: its +0 is a pointer whose +4 is followed, not a vftable).
class CMorphSource { public:
    CThingDef*    m_pDef;                               // +0x00
    unsigned char _pad[0xc8 - 0x04];
    float         m_morphTime;                          // +0xc8
};

struct CScriptOwner {
    CMorphSource* m_pThing;                                   // +0x00
};

struct CActionSummonerLightningAttackTarget {
    CScriptOwner*   m_pOwner;                           // +0x00
    unsigned char   _pad[0x4c - 0x04];
    CAmbientCube    m_particleMorphs;                   // +0x4c
    void OnActivate();                                  // 0x00C36340
    void InitParticleMorphs(const C3DVector& factors);
};

void CActionSummonerLightningAttackTarget::InitParticleMorphs(const C3DVector& factors)
{
    m_particleMorphs.UpdateLevel(1000.0f / m_pOwner->m_pThing->m_pDef->m_pMorphDef->m_rate);
    m_particleMorphs.InterpolateLevel(factors, m_pOwner->m_pThing->m_morphTime);
    OnActivate();
}
