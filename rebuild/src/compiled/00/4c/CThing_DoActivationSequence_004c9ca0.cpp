// Leaf: ?DoActivationSequence@CThing@@QAE_NXZ
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#include "engine/CThing.h"
#include "engine/CThingManager.h"

inline void CThing::Kill(bool immediately)
{
    if (Dead || Dying || KillLocked)
        return;
    if (immediately && !PreOnKill())
        return;
    Dying = true;
    if (immediately) {
        DeathPersistent = true;
        OnDie();
    }
    OnKill();
    Dead = true;
    UpdateThingScanInclusion();
    GetPCurrentThingManager()->AddToDeadList(*this);
    GetPCurrentThingManager()->RemoveFromRenderList(*this);
}

bool CThing::DoActivationSequence()
{
    if (OnCreate()) {
        InitialActivate();
        OnInitialActivate();
        return true;
    }
    Kill(false);
    return false;
}