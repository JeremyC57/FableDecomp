// CGameScriptInterface::SetCreatureNotReload(const CScriptThing& thing) const -- the script thing's thing, when it exists and is not dead, is reported killed to the world's thing manager
// Leaf: ?SetCreatureNotReload@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088FD90, length 48 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CScriptThing::GetPThing (slot 11, no validity check), CWorld::GetThingManager (slot 3), CThingManager::OnThingKill @ 0x00520C80.
// Shape: the thing is pushed before the virtual call, `ret 4`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGMANAGER_ONTHINGKILL
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CThingManager.h"

void CGameScriptInterface::SetCreatureNotReload(const CScriptThing& thing) const
{
    CThing* t = thing.GetPThing();
    if (t && !t->IsDead())
        World->GetThingManager().OnThingKill(*t);
}
