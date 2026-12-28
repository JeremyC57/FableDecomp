// CGameScriptInterface::EntityGiveGold(const CScriptThing& thing, long amount) const -- add gold to the thing's gold component
// Leaf: ?EntityGiveGold@CGameScriptInterface@@UBEXABVCScriptThing@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089DC70, slot 520 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCGOLD_ADDGOLD
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCGold.h"

void CGameScriptInterface::EntityGiveGold(const CScriptThing& thing, long amount) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCGold* gold;
        if (p->GetTC(&gold))
            gold->AddGold(amount);
    }
}
