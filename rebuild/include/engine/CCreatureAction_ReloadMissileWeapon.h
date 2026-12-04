#ifndef FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#define FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
class CCreatureAction_ReloadMissileWeapon : public CCreatureActionBase {
public:
    CCreatureAction_ReloadMissileWeapon(CThingCreatureBase& creature);
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
private:
    CIntelligentPointer<CThingObject> PAmmo;
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ReloadMissileWeapon) == 0xb0);
#endif
