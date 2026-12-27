// CTCSwitchableNavigation::~CTCSwitchableNavigation() -- when its navigation map is active, un-blocks the parent thing's switchable nodes, then ~CTCBase (tail jump)
// Leaf: ??1CTCSwitchableNavigation@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007876D0, length 71 bytes. Vtable 0x0123C02C (CTCSwitchableNavigation).
// Callees: CTCBase::GetWorld() @ 0x00686A70 (returns the global world's +0x24; manifest "CViewBase::GetDisplayEngine" is
// propagated, as noted in the landed 0x008EC7E0), CNavigatorManager::IsNavigationMapActivated(long) @ 0x00A14EB0,
// CNavigatorManager::SetSwitchableNodesAsBlocked(long, unsigned __int64, bool) @ 0x00A15470, CTCBase::~CTCBase @ 0x00686830.
// Ego_r.pdb CTCSwitchableNavigation (0x10): MapIndex +0x0c. The world holds the navigator manager at +0x48; the parent
// thing's 64-bit id is read from +0x18/+0x1c and masked to 40 bits (`and eax,0FFh` on the high dword).
// Shape: a user destructor (it stores its own vtable first); the manager is a named local taken right after GetWorld
// (kept in edi for both calls).
// Model: engine/CTCSwitchableNavigation.h, FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION. VC7.1 gives the copy of the deleting destructor the mode of the first function of
//   the file that uses the class table; its home 0x004D486F is compiled for size (28 bytes). Without the helper below the copy has 30.
extern "C" int __cdecl _purecall();
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_SWITCHABLENODES
#define FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CNavigatorManager.h"
#pragma optimize("s", on)
#include "engine/CTCSwitchableNavigation.h"

namespace {
// Fidelity: scaffolding, not retail (never called): the first user of the class table, compiled for size, so that the copy of the deleting destructor equals its home.
CTCSwitchableNavigation* MakeNavigation(CThing& thing) { return new CTCSwitchableNavigation(thing); }
}
#pragma optimize("", on)
CTCSwitchableNavigation::~CTCSwitchableNavigation()
{
    _purecall();
    CNavigatorManager* navigator = &GetWorld().GetNavigatorManager();
    if (navigator->IsNavigationMapActivated(MapIndex))
        navigator->SetSwitchableNodesAsBlocked(MapIndex, ParentThing->GetUniqueID() & 0xFFFFFFFFFFui64, false);
}
