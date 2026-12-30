// CAIStateGroup_GameMaster::InitCreaturePosition() -- acquire work building and seat, place the creature, then run replacement cleanup.
// Leaf: ?InitCreaturePosition@CAIStateGroup_GameMaster@@MAE_NXZ
// Naming (agent BEH59 rS1, 2026-12-07): respelt from the made-up ?InitCreaturePosition@CAIStateGroup_GameMaster@@QAE_NXZ to the PDB
//   ?InitCreaturePosition@CAIStateGroup_GameMaster@@MAE_NXZ (Ego_r + FableWin): protected virtual, as the GameMaster vftable 0x0128BFC4 binds it at
//   slot 3 (engine/CAIStateGroup_GameMaster.h declares it so).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR_DECL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_GameMaster.h"

extern float GameMasterPlacementRadius;   // 0x0138CEC8

bool CAIStateGroup_GameMaster::InitCreaturePosition()
{
    PPub = GetCreature().GetWorkBuilding();
    if (IS_THING_ALIVE(PPub) && GetSeat()) {
        bool placed = GetCreature().AutoPlaceNear(Pos, GameMasterPlacementRadius);
        OnReplace();
        return placed;
    }
    return false;
}
