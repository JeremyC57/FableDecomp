#ifndef FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#define FABLE_ENGINE_CCREATUREACTION_RELOADMISSILEWEAPON_H
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON
class CCreatureActionBase;
#endif
class CCreatureAction_ReloadMissileWeapon : public CCreatureActionBase {
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
#endif
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_RELOADMISSILEWEAPON_COPY_CTOR
    CCreatureAction_ReloadMissileWeapon(const CCreatureAction_ReloadMissileWeapon& other);    // 0x00719DD0 (account C, 2026-12-25; off by default)
#endif
    CCreatureAction_ReloadMissileWeapon(CThingCreatureBase& creature);
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON
    virtual void PerformAction();
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON
    virtual CCreatureActionBase* Clone() const;
#endif
private:
    CIntelligentPointer<CThingObject> PAmmo;
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CCreatureAction_ReloadMissileWeapon) == 0xb0);
#endif
