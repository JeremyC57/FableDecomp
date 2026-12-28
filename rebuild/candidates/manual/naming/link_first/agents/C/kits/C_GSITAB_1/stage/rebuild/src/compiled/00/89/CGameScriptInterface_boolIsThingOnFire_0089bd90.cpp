// CGameScriptInterface::IsThingOnFire(const CScriptThing& thing) const -- whether the thing burns
// Leaf: ?IsThingOnFire@CGameScriptInterface@@UBE_NABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089BD90, slot 584 of the class table 0x01260F0C (its one reference).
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
#include "engine/CTCFlammable.h"

bool CGameScriptInterface::IsThingOnFire(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        const CThing* p = thing.GetPThing();
        const CTCFlammable* flammable;
        if (p->PeekTC(&flammable))
            return flammable->IsOnFire();
    }
    return false;
}
