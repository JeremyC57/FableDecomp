// Leaf: ?OnReplace@CAIStateGroup_TavernServer@@MAEXXZ
// Flags: /Os
// Fidelity: scaffolding, not retail. The object pointer constructor and scalar deleting
// destructor use their size-mode owners, as in GoToWell. The building pointer uses speed mode.
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_TAVERN_SERVER_REPLACE_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SETPUSHABLEBYHERO
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingObject.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_TavernServer.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCTavernJug.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_TavernServer::OnReplace()
{
    if (IsCarryingJug()) {
        CTCCarryable* ptc_carryable;
        if (IS_THING_ALIVE(PJug) && PJug->GetTC(&ptc_carryable)) {
            long carry_slot = ptc_carryable->GetCarrySlotActive();
            CTCCarrying* ptc_carrying;
            if (GetCreature().GetTC(&ptc_carrying)) {
                CThing* pjug = ptc_carrying->GetThingInCarrySlot(carry_slot);
                if (IS_THING_ALIVE(pjug)) {
                    ptc_carrying->RemoveThingInCarrySlot(carry_slot, false);
                    CTCTavernJug* tc_tavern_jug;
                    if (pjug->GetTC(&tc_tavern_jug)) {
                        tc_tavern_jug->ReplaceJug();
                        tc_tavern_jug->OnBar = true;
                    }
                }
            }
        }
        CTCCreatureModeManager* ptc_mode_manager;
        if (!GetCreature().GetTC(&ptc_mode_manager)) {
            FABLE_RETAIL_ASSERT(false);
        }
        ptc_mode_manager->RemoveMode(NCreatureMode::MODE_HOLD_JUG);
        ptc_mode_manager->RemoveMode(NCreatureMode::MODE_SERVE_CUSTOMER);
    }
    FreeServingPoint();
    FreeBarPoint();
    PJug = 0;
    PBar = 0;
    PTable = 0;
    PPub = 0;
    PTankard = 0;
    SetPushableByHero(true);
}
