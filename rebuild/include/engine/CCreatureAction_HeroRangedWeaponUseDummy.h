#ifndef FABLE_ENGINE_CCREATUREACTION_HERORANGEDWEAPONUSEDUMMY_H
#define FABLE_ENGINE_CCREATUREACTION_HERORANGEDWEAPONUSEDUMMY_H
#ifdef FABLE_RETAIL_CWORLD_HERO_RANGED_DUMMY
#include "engine/CCombatActionBase.h"
// TU-local class in world_event.obj. The landed constructor and both PDBs agree
// on the reference parameter. Retail RTTI gives the anonymous scope 13af75c9.
namespace {
class CCreatureAction_HeroRangedWeaponUseDummy : public CCombatActionBase {
public:
    CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_HeroRangedWeaponUseDummy) == 0x114);
}
#endif
#endif
