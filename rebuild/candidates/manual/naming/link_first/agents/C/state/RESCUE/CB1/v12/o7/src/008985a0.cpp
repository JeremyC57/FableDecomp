// CGameScriptInterface::IsReportedOrUnreportedCrimeKnown(const CScriptThing& thing) const -- whether the village knows of a crime
// Leaf: ?IsReportedOrUnreportedCrimeKnown@CGameScriptInterface@@UBE_NABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008985A0, slot 136 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_ISREPORTEDORUNREPORTEDCRIMEKNOWN
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCVillage.h"

bool CGameScriptInterface::IsReportedOrUnreportedCrimeKnown(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCVillage* village;
        if (p->GetTC(&village))
            return village->IsReportedOrUnreportedCrimeKnown();
    }
    return false;
}
