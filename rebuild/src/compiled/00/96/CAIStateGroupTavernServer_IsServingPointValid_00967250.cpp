// CAIStateGroup_TavernServer::IsServingPointValid() -- is the reserved seat of the tavern table still valid
// Leaf: ?IsServingPointValid@CAIStateGroup_TavernServer@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00967250, length 108 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound
// @ 0x0040F020 (inlined GetInterface, type 0xB8 = bit 24 of the presence word at +0x34),
// CTCTavernTable::GetSeatState(long) @ 0x007B8570 (manifest label "CTCInventoryBase::GetSelectedCategory" is
// propagated across a byte-identical body and rejected).
//
// Shape: the table thing comes from PTable (+0x24); its tavern-table component (interface 0xB8) is fetched with
// the landed out-parameter GetInterface template (the component lands in eax, the miss path reads the never-
// written frame slot that also held the key). The seat index (+0x94, SeatIndex) is checked on the component;
// an invalid seat is forgotten (-1). The false path returns the call's own al (no `xor al,al`): the result is a
// named bool local returned on both paths, the true path's `mov al,1` is the constant-folded `return ok`.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTAVERNTABLE_GETSEATSTATE
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_TavernServer.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCTavernTable.h"

bool CAIStateGroup_TavernServer::IsServingPointValid()
{
    CTCTavernTable* table;
    PTable->GetTC(&table);
    if (!table->GetSeatState(SeatIndex)) {
        SeatIndex = -1;
        return false;
    }
    return true;
}
