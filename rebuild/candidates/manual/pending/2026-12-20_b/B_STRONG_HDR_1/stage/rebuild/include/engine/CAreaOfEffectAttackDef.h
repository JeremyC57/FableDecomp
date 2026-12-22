#ifndef FABLE_ENGINE_CAREAOFEFFECTATTACKDEF_H
#define FABLE_ENGINE_CAREAOFEFFECTATTACKDEF_H
// Members: Ego_r.pdb type record of CAreaOfEffectAttackDef (four members after the CParentDefClassBase part; retail base size 0x3C).
#include "engine/CParentDefClassBase.h"
class CAreaOfEffectAttackDef : public CParentDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CAreaOfEffectAttackDef"); }
    long  TrapIndex;                                         // +0x3c
    long  ExplosionIndex;                                    // +0x40
    float ObstructionRadius;                                 // +0x44
    float ObstructionLifeTime;                               // +0x48
};
FABLE_STATIC_ASSERT(sizeof(CAreaOfEffectAttackDef) == 0x4c);
#endif
