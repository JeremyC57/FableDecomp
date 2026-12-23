#ifndef FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#define FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
class CCreatureActionBase;
class CCreatureAction_ReloadMissileWeapon : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_ReloadMissileWeapon(CThingCreatureBase& creature);
private:
    CIntelligentPointer<CThingObject> PAmmo;
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ReloadMissileWeapon) == 0xb0);
#endif
