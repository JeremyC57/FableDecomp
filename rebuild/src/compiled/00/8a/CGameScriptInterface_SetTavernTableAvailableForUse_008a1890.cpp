// CGameScriptInterface::SetTavernTableAvailableForUse(const CScriptThing& thing, bool available) const -- let the villagers use the tavern table or not
// Leaf: ?SetTavernTableAvailableForUse@CGameScriptInterface@@UBEXABVCScriptThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A1890, slot 743 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#define FABLE_RETAIL_CTCTAVERNTABLE_SETAVAILABLEFORUSE
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCTavernTable.h"

void CGameScriptInterface::SetTavernTableAvailableForUse(const CScriptThing& thing, bool available) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCTavernTable* table;
        if (p->GetTC(&table))
            if (table)
                table->SetAvailableForUse(available);
    }
}
