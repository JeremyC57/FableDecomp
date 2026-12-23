// Leaf: ?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z
// CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute at 0x00903F30.
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"

#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
EMovementType FABLE_FASTCALL GFConvertScriptMoveTypeToAIMoveType(EScriptEntityMoveType move_type)
{
    switch (move_type) {
    case ENTITY_MOVE_WALK:
        return AI_MOVEMENT_WALKING;
    case ENTITY_MOVE_RUN:
        return AI_MOVEMENT_RUNNING;
    case ENTITY_MOVE_SNEAK:
    default:
#ifdef _MSC_VER
        // Both named cases have returned. Unknown movement values use sneaking too.
        __assume(move_type != ENTITY_MOVE_WALK && move_type != ENTITY_MOVE_RUN);
#endif
        return AI_MOVEMENT_SNEAKING;
    }
}

void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(
    const CScriptThing& route, EScriptEntityMoveType move_type,
    bool wait, bool avoid_dynamic_obstacles)
{
    if (IS_THING_ALIVE(PThing) && route.IsAlive()) {
        const CThing* proute = route.GetPThing();
        if (proute->HasTC(TCI_PRE_CALCULATED_NAVIGATION_ROUTE)) {
            EMovementType ai_move_type = GFConvertScriptMoveTypeToAIMoveType(move_type);
            CTCScriptedControl* ptc_script_control;
            PThing->GetTC(&ptc_script_control);
            ptc_script_control->AddAction(new NTCScriptedControl::CActionMoveTo(
                *proute, ai_move_type, true, avoid_dynamic_obstacles));
            if (wait)
                WaitWhilePerformingTasks();
        }
    }
}

void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& target,
    float proximity, EScriptEntityMoveType move_type, bool wait, bool avoid_dynamic_obstacles,
    bool ignore_path_preferability, bool face_movement)
{
    if (IS_THING_ALIVE(PThing) && target.IsAlive()) {
        CThing* ptarget = target.GetPThing();
        CTCScriptedControl* ptc_script_control;
        PThing->GetTC(&ptc_script_control);
        EMovementType ai_move_type = GFConvertScriptMoveTypeToAIMoveType(move_type);
        ptc_script_control->AddAction(new NTCScriptedControl::CActionMoveTo(
            *ptarget, ai_move_type, proximity, face_movement, avoid_dynamic_obstacles,
            false, false, false, ignore_path_preferability));
        if (wait)
            WaitWhilePerformingTasks();
    }
}

void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(
    CScriptThing& box, EScriptEntityMoveType move_type, bool avoid_dynamic_obstacles)
{
    if (IS_THING_ALIVE(PThing)) {
        CThing* pbox = box.GetPThing();
        if (IS_THING_ALIVE(pbox)) {
            CTCScriptedControl* ptc_script_control;
            PThing->GetTC(&ptc_script_control);
            EMovementType ai_move_type = GFConvertScriptMoveTypeToAIMoveType(move_type);
            ptc_script_control->AddAction(new NTCScriptedControl::CActionMoveTo(
                *pbox, ai_move_type, 1.5f, true, avoid_dynamic_obstacles, true, true, true, false));
            ptc_script_control->AddAction(new NTCScriptedControl::CActionTurnToFacePosition(
                pbox->GetPos(), 0.013888889f));
            ptc_script_control->AddAction(new NTCScriptedControl::CActionPickUpGenericBox(*pbox));
        }
    }
}
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& position,
    float proximity, EScriptEntityMoveType move_type, bool wait, bool avoid_dynamic_obstacles)
{
    if (IS_THING_ALIVE(PThing)) {
        CTCScriptedControl* ptc_script_control;
        PThing->GetTC(&ptc_script_control);
        EMovementType ai_move_type = GFConvertScriptMoveTypeToAIMoveType(move_type);
        ptc_script_control->AddAction(new NTCScriptedControl::CActionMoveTo(
            position, ai_move_type, proximity, true, avoid_dynamic_obstacles));
        if (wait)
            WaitWhilePerformingTasks();
    }
}
