#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONFIREPROJECTILEWEAPON_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONFIREPROJECTILEWEAPON_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
class CCreatureActionBase;
namespace NTCScriptedControl {
class CActionFireProjectileWeapon : public CTCScriptedControl::CActionBase {
public:
    CActionFireProjectileWeapon(const CThing&);
    virtual void OnAdd();
    virtual void Update();
    virtual CCharString GetActionName() const;
private:
    CScriptThing PTarget;
    std::list<CCountedPointer<CCreatureActionBase> > ActionList;
    long CurrentActionIndex;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionFireProjectileWeapon) == 32);
#endif
