// The editor Update calls GetSeat with both default arguments. Retail expands its unscripted path.
// Leaf: ?Update@CAIStateGroup_GoToPub@@MAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
class CTCBase;
#define FABLE_RETAIL_GOTOPUB_DRINK_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ORIGINAL_SETPTR_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCTAVERNTABLE_SEAT
#define FABLE_RETAIL_CTCTAVERNTABLE_LIFETIMES_PASS23
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_WALKTOSEATANDSIT
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_UPDATE_PASS24
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERFORMACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISFREETOPERFORMACTION
#define FABLE_RETAIL_CTCTAVERNTABLE_FREESEAT
#define FABLE_RETAIL_CTCTAVERNTABLE_SEATS
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCAISCRATCHPAD_TABLESEAT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDREMOVEMODE
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCTavernTable.h"
#include "engine/CTCTavernTankard.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/campfire_types.h"
#include "engine/CRightHandedSet.h"
#include "engine/GFDebugPDynamicCast.h"
inline bool CAIStateGroup_GoToPub::GetSeat(CThing* table, const CCharString* text)
{
    if (table && text) {
        PTable = CIntelligentPointer<CThingObject>(GFDebugPDynamicCast(table, (CThingObject*)0));
        CTCTavernTable* tc_tavern_table;
        if (PTable->GetTC(&tc_tavern_table) &&
            tc_tavern_table->GetSeat(GetCreature(), Pos, RHSet, ActionPointIndex, SeatIndex, text)) {
            {
                CIntelligentPointer<CThing> tankard(tc_tavern_table->GetTankard(SeatIndex));
                PTankard = tankard;
            }
            return true;
        }
        ActionPointIndex = -1;
        return false;
    }

    std::list<CThingObject*> tables;
    CTCThingOwner* tc_thing_owner;
    if (IS_THING_ALIVE(PPub) && PPub->GetTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator object_it = objects.begin();
             object_it != objects.end(); ++object_it) {
            if (IS_THING_ALIVE(*object_it) && (*object_it)->HasTC(TCI_TAVERN_TABLE))
                tables.push_back(GFDebugPDynamicCast((*object_it).Get(), (CThingObject*)0));
        }
    } else {
        return false;
    }
    if (tables.empty())
        return false;

    PTable = CIntelligentPointer<CThingObject>((CThingObject*)0);
    while (!tables.empty()) {
        long index = GFRandom(tables.size(), GetPWorldSeed());
        std::list<CThingObject*>::iterator table_it;
        for (table_it = tables.begin(); table_it != tables.end(); ++table_it) {
            if (index == 0) {
                PTable = CIntelligentPointer<CThingObject>(*table_it);
                break;
            }
            --index;
        }
        CTCTavernTable* tc_tavern_table;
        if (PTable->GetTC(&tc_tavern_table) &&
            tc_tavern_table->GetSeat(GetCreature(), Pos, RHSet, ActionPointIndex, SeatIndex, 0)) {
            PTankard = CIntelligentPointer<CThing>(tc_tavern_table->GetTankard(SeatIndex));
            return true;
        }
        tables.erase(table_it);
    }
    ActionPointIndex = -1;
    return false;
}

void CAIStateGroup_GoToPub::Update()
{
    if (!GetSeat()) {
        Terminate();
        return;
    }
    EAIActionReturn ret = AI_ACTION_FAILED;
    if (!WalktoSeatAndSit(true)) {
        Terminate();
        return;
    }
    FrameLeavePub = (long)(CWorld::GetFrame() + CMainGameComponent::GetConstantFPS() * (100.0f + GFRandom(100, GetPWorldSeed())));
    bool to_continue = true;
    do {
        CTCTavernGame* tc_tavern_game = 0;
        PTable->GetTC(&tc_tavern_game);
        if (tc_tavern_game && tc_tavern_game->IsGameBeingPlayed()) {
            if (!HandsOffMode) {
                HandsOffMode = true;
                CTCCreatureModeManager* ptc_mode_manager;
                GetCreature().GetTC(&ptc_mode_manager);
                ptc_mode_manager->AddMode(0x2d);
            }
            ret = AIAction_DoNothing();
            to_continue = ret == AI_ACTION_IN_PROGRESS;
        } else {
            if (HandsOffMode) {
                HandsOffMode = false;
                CTCCreatureModeManager* ptc_mode_manager;
                GetCreature().GetTC(&ptc_mode_manager);
                ptc_mode_manager->RemoveMode(0x2d);
            }
            to_continue = ChooseAction(true);
        }
        CTCAIScratchpad* tc_ai_scratchpad;
        GetCreature().GetTC(&tc_ai_scratchpad);
        UnderScriptControl = tc_ai_scratchpad->GetSeatName() != "" && tc_ai_scratchpad->GetTableName() != "";
    } while (IsStaffed() && to_continue && (FrameLeavePub > CWorld::GetFrame() || UnderScriptControl));
    if (!IsStopping() && !HandsOffMode && IS_THING_ALIVE(PTankard)) {
        CTCTavernTankard* tc_tavern_tankard;
        PTankard->GetTC(&tc_tavern_tankard);
        while (tc_tavern_tankard->Fullness != 0.0f) {
            if (!Drink()) {
                Terminate();
                return;
            }
        }
    }
    if (Sitting) {
        Sitting = false;
        if (IS_THING_ALIVE(PTable)) {
            CTCTavernTable* tc_tavern_table;
            PTable->GetTC(&tc_tavern_table);
            tc_tavern_table->SetSeatState(SeatIndex, false);
        }
        CBrainOutput output;
        const CCreatureActionBase& action = CCreatureAction_GetUpFromSitting(GetCreature(), "SIT_AT_TABLE_OUTOF", 0, false);
        if (GetCreature().IsFreeToPerformAction(action)) {
            output.SetAsPerformAction(action);
            PBrain->SetOutput(output);
        }
        FreeSeat();
        CTCCreatureModeManager* ptc_mode_manager;
        GetCreature().GetTC(&ptc_mode_manager);
        ptc_mode_manager->RemoveMode(0xb);
    }
    NextFramePub = (long)(CWorld::GetFrame() + CMainGameComponent::GetConstantFPS() * 60.0f);
    PayAtBar();
    AIAction_MinionWander(AI_MOVEMENT_WALKING, 0);
    Terminate();
}
