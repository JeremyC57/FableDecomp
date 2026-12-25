#ifndef FABLE_ENGINE_CCREATUREACTION_SUMMONERSHEATHEWEAPON_H
#define FABLE_ENGINE_CCREATUREACTION_SUMMONERSHEATHEWEAPON_H
// CCreatureAction_SummonerSheatheWeapon. Fable.exe RTTI (table 0x0128360C): CCreatureAction_SummonerSheatheWeapon : CCreatureAction_SheatheWeapons :
// CCombatActionBase. Member functions: Ego_r.pdb and FableWin.pdb name sets; no data member of its own (Ego_r.pdb sizeof 0x130 = the base class).
// The compiler-made members are not declared. Needs FABLE_RETAIL_CCREATUREACTIONBASE and the switches of engine/CCombatActionBase.h.
#include "engine/CCreatureAction_SheatheWeapons.h"
class CCreatureAction_SummonerSheatheWeapon : public CCreatureAction_SheatheWeapons {
public:
    CCreatureAction_SummonerSheatheWeapon(CThingCreatureBase& creature);   // 0x008CBF00
    virtual void PerformAction();                                          // 0x008CB780
    virtual CCreatureActionBase* Clone() const;
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CCreatureAction_SummonerSheatheWeapon) == 0x118);
#endif // FABLE_ENGINE_CCREATUREACTION_SUMMONERSHEATHEWEAPON_H
