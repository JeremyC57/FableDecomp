// CGameScriptInterface::EntityGetSex(const CScriptThing&) const -- the sex of a creature, 0 for any other thing
// Leaf: ?EntityGetSex@CGameScriptInterface@@UBE?AW4ESex@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088EA50, slot 513 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"

ESex CGameScriptInterface::EntityGetSex(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        if (p->GetTypeFlags() & 8)
            return static_cast<CThingCreatureBase*>(p)->GetSex();
    }
    return (ESex)0;
}
