// CTCSwitchableNavigation::OnSetInLimbo(bool inLimbo) -- a thing in limbo stops blocking: set its switchable nodes as blocked exactly when it leaves limbo
// Leaf: OnSetInLimbo
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007875D0, length 70 bytes (`ret 4`); vtable 0x0123C02C (CTCSwitchableNavigation) slot 16, the CTCBase OnSetInLimbo(bool) slot. Ego_r ?OnSetInLimbo@CTCSwitchableNavigation@@UAEX_N@Z.
// Callees: CTCBase::GetWorld() @ 0x00686A70 (manifest "CViewBase::GetDisplayEngine", propagated),
// CNavigatorManager::IsNavigationMapActivated(long) const @ 0x00A14EB0, CNavigatorManager::SetSwitchableNodesAsBlocked(long,
// unsigned __int64, bool) @ 0x00A15470 (Ego_r ?SetSwitchableNodesAsBlocked@CNavigatorManager@@QAEXJ_K_N@Z).
// Layout: Ego_r.pdb CTCSwitchableNavigation (0x10 bytes): MapIndex +0x0c; CWorld::PNavigationManager +0x48; CThing::UniqueID
// (ulong64) +0x18, passed masked to 40 bits (`and ecx,0FFh` on the high word).
// Shape: the navigation manager is a named local (edi) across both calls.
class C3DVector;

class CNavigatorManager { public:
    bool IsNavigationMapActivated(long mapIndex) const;     // 0x00A14EB0
    void SetSwitchableNodesAsBlocked(long mapIndex, unsigned __int64 uid, bool blocked);   // 0x00A15470
};

class CWorld { public:
    unsigned char      _pad[0x48];
    CNavigatorManager* PNavigationManager;                  // +0x48 scoped_ptr<CNavigatorManager>
};

#include "engine/CThing.h"

// NF486 class port (2026-11-29, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCSwitchableNavigation stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCSwitchableNavigation : public CTCBase { public:
    long    MapIndex;                                       // +0x0c
    void OnSetInLimbo(bool inLimbo);
};

void CTCSwitchableNavigation::OnSetInLimbo(bool inLimbo)
{
    CNavigatorManager* navigation = GetWorld().PNavigationManager;
    if (navigation->IsNavigationMapActivated(MapIndex))
        navigation->SetSwitchableNodesAsBlocked(MapIndex, ParentThing->GetUniqueID() & 0xFFFFFFFFFFui64, !inLimbo);
}