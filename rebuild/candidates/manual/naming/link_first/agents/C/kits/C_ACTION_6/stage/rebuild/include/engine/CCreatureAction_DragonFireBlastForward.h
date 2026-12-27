#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBLASTFORWARD_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBLASTFORWARD_H
#ifdef FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#include "engine/CCreatureAction_DragonFireBlastBase.h"
class CCreatureAction_DragonFireBlastForward : public CCreatureAction_DragonFireBlastBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTFORWARD_CONSTRUCTORS
    // Opt-in (account C, 2026-12-25), off by default: the constructor as in Ego_r.pdb and FableWin.pdb. Declaration only.
    CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target);   // 0x00953750
#else
    CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature,CThing& target) : CCreatureAction_DragonFireBlastBase(creature,target) {}
#endif
    virtual CCreatureActionBase* Clone() const;
#ifdef FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27
    virtual void Initialise();
#endif
};
#endif
#endif
