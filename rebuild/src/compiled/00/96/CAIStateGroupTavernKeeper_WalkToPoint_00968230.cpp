// CAIStateGroup_TavernKeeper::WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation) -- while the pub and bar live: walk to the point (retrying while in progress), then turn to look along the point's forward axis; true when both finished
// Leaf: ?WalkToPoint@CAIStateGroup_TavernKeeper@@QAE_NABVC3DVector@@ABVCRightHandedSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00968230, length 368 bytes (`ret 8`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PBar +0x1c, PPub +0x24), CAIStateGroupBase::AIAction_MoveToPos @ 0x0097EC00 /
// AIAction_LookAtPos @ 0x0097D580 (C3DVector by value), CThingPhysical::PeekPos @ 0x006A4D00.
// Shape: the constant 1 lives in ebx (bool pushes and the dead-bit tests); the look target is `forward + position` with the forward copied through C3DVector's
// copy constructor and the sum built by a three-float constructor (Z first).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_RECEIVEPAYMENT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_TavernKeeper::WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation)
{
    EAIActionReturn result;
    do {
        if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
            return false;
        bool reached;
        result = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, point, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result != AI_ACTION_FINISHED)
        return false;
    C3DVector forward = orientation.GetForward();
    C3DVector look = forward + GetCreature().PeekPos();
    do {
        if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
            return false;
        result = AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, look, 0x11, 0.01f);
    } while (result == AI_ACTION_IN_PROGRESS);
    return result == AI_ACTION_FINISHED ? true : false;
}
