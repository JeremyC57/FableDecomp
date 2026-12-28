// CGameScriptInterface::SetFireToThing(const CScriptThing& thing) const -- set the thing on fire
// Leaf: ?SetFireToThing@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089BCD0, slot 582 of the class table 0x01260F0C (its one reference).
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

void CGameScriptInterface::SetFireToThing(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCFlammable* flammable;
        if (p->GetTC(&flammable))
            flammable->SetOnFire();
    }
}
