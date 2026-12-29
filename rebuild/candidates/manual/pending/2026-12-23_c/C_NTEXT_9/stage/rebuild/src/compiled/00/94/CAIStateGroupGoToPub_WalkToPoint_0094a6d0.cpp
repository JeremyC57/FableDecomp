// CAIStateGroup_GoToPub::WalkToPoint(const C3DVector&, const CRightHandedSet&) -- walk to the pub point while the pub and the bar live, then turn to look along the point's forward direction; on any failure free the bar point
// Leaf: ?WalkToPoint@CAIStateGroup_GoToPub@@IAE_NABVC3DVector@@ABVCRightHandedSet@@@Z
// Copy constructor: the C3DVector model DECLARES its memberwise copy constructor (retail's header class has one); with the
// implicit copy VC7.1 schedules the copies differently (found by the retry-10 copy-constructor sweep).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A6D0, length 361 bytes (`ret 8`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CAIStateGroupBase::AIAction_MoveToPos @ 0x0097EC00,
//          CThing::GetPosition const @ 0x006A4D00, CAIStateGroupBase::AIAction_LookAtPos @ 0x0097D580,
//          CAIStateGroup_GoToPub::FreeBarPoint @ 0x00949320.
// Globals: none (0.01f look tolerance is an immediate).
// Layout: engine/CAIStateGroupBase.h (PBrain +4) + Ego_r.pdb CAIStateGroup_GoToPub PPub +0x14, PBar +0x1C
//          (CIntelligentPointer); CRightHandedSet Up +0, Forward +0xC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_BARPOINT_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_GoToPub::WalkToPoint(const C3DVector& pos, const CRightHandedSet& rhSet)
{
    EAIActionReturn result;
    do {
        if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
            goto failed;
        bool reached;
        result = AIAction_MoveToPos((EAIActionRepeat)2, pos, reached, (EMovementType)3, true, true, 0, true, 0.0f);
    } while (result == 4);
    if (result == 2) {
        C3DVector forward = rhSet.GetForward();
        C3DVector lookAt = forward + GetCreature().PeekPos();
        do {
            if (!IS_THING_ALIVE(PPub) || !IS_THING_ALIVE(PBar))
                goto failed;
            result = AIAction_LookAtPos((EAIActionRepeat)2, lookAt, 0x11, 0.01f);
        } while (result == 4);
        if (result == 2)
            return true;
    }
failed:
    FreeBarPoint();
    return false;
}
