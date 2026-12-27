// CGameScriptInterface::IsEntityWieldingRangedWeapon(const CScriptThing&) const
// Leaf: ?IsEntityWieldingRangedWeapon@CGameScriptInterface@@UBE_NABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00890250, slot 198 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"

bool CGameScriptInterface::IsEntityWieldingRangedWeapon(const CScriptThing& thing) const
{
    CThing* p = thing.GetPThing();
    if (IS_THING_ALIVE(p))
        return CTCCarrying::IsThingCarryingRangedWeapon(*p);
    return false;
}
