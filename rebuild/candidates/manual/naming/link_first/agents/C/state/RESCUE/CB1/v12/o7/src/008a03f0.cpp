// CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing&) const -- the thing chooses its own target again
// Leaf: ?ClearThingBestEnemyTarget@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A03F0, slot 452 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE
#define FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingAI.h"

void CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CTCTargetingAI* targeting;
        if (thing.GetPThing()->GetTCOfLeafType(&targeting))
            targeting->SetScriptTargetOverride(0);
    }
}
