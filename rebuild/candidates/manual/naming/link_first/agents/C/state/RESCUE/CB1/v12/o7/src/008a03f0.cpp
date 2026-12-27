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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE
#define FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingAI.h"

void CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CTCTargetingAI* targeting;
        if (thing.GetPThing()->GetTCOfLeafType(&targeting))
            targeting->SetScriptTargetOverride(0);
    }
}
