// CGameScriptInterface::EntityResetForceToLookAt(const CScriptThing& thing) const -- the thing looks where it likes again
// Leaf: ?EntityResetForceToLookAt@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089D970, slot 501 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"

void CGameScriptInterface::EntityResetForceToLookAt(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCTargetingBase* targeting;
        if (p->GetTC(&targeting))
        {
            targeting->SetPScriptOverrideInterestingThing(0);
            targeting->SetScriptOverrideIgnoreEverything(false);
        }
    }
}
