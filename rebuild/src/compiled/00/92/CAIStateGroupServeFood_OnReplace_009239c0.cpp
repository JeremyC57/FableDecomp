// CAIStateGroup_ServeFood::OnReplace() -- give up the table: free the serving point, and if the creature still carries live food, drop it, kill it and tell the table; then forget the table, the seat and the action point
// Leaf: ?OnReplace@CAIStateGroup_ServeFood@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009239C0, 224 bytes, slot 10 of the vftable 0x0128AA1C.
// Callees: CVectorMap::LowerBound 0x0040F020 (two expanded GetTC lookups), CTCTavernTable::FreeServingPoint 0x007B9090 and SetFood 0x007B85F0,
//   CTCCarrying::GetThingInPrimarySlot 0x006A1440 and RemoveThingFromPrimarySlot 0x006A1E00, CThing::Kill 0x004C9B80.
// Model: engine/CAIStateGroup_ServeFood.h (_VIRTUAL_MODEL) with the shared brain, creature, carrying and table headers; no class of its own.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNTABLE_SEATS
#define FABLE_RETAIL_CTCTAVERNTABLE_SETFOOD
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_ServeFood.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCTavernTable.h"

void CAIStateGroup_ServeFood::OnReplace()
{
    if (Table != 0) {
        CTCTavernTable* table;
        Table->GetTC(TCI_TAVERN_TABLE, &table);
        table->FreeServingPoint(ServeActionPoint);
        table->BeingServed = false;
        CTCCarrying* carrying;
        GetCreature().GetTC(TCI_CARRYING, &carrying);
        CThing* food = carrying->GetThingInPrimarySlot();
        if (food != 0 && !food->IsDead()) {
            carrying->RemoveThingFromPrimarySlot(false);
            food->Kill(true);
            table->SetFood(Seat, 0);
        }
        Seat = -1;
        ServeActionPoint = -1;
        Table = 0;
    }
}
