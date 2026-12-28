// CGameScriptInterface::EntityGetBossPhase(const CScriptThing& thing) const -- the phase of a boss, 0 for any other thing
// Leaf: ?EntityGetBossPhase@CGameScriptInterface@@UBEJABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089DD30, slot 522 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCBoss.h"

long CGameScriptInterface::EntityGetBossPhase(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCBoss* boss;
        if (p->GetTC(&boss))
            return boss->GetBossPhase();
    }
    return 0;
}
