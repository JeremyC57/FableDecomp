#ifndef FABLE_ENGINE_CBALVERINEBATTLEDEF_H
#define FABLE_ENGINE_CBALVERINEBATTLEDEF_H
// Members: Ego_r.pdb type record of CBalverineBattleDef (three members after the CParentDefClassBase part; retail base size 0x3C).
#include "engine/CParentDefClassBase.h"
class CBalverineBattleDef : public CParentDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CBalverineBattleDef"); }
    float SecondsBetweenLunges;                              // +0x3c
    float LungeAttackDamage;                                 // +0x40
    float TimeInTrees;                                       // +0x44
};
FABLE_STATIC_ASSERT(sizeof(CBalverineBattleDef) == 0x48);
#endif
