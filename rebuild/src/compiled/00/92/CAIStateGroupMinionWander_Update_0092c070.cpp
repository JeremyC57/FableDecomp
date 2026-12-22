// CAIStateGroup_MinionWander::Update() -- wander loop: wander and idle; when the creature has strayed out of its wander circle (the scratchpad centre and max distance for state 4, else its start position and 10) walk back, then idle; repeat while DoNothing keeps running
// Leaf: ?Update@CAIStateGroup_MinionWander@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092C070, length 491 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xAA = CTCAIScratchpad, bit 10 of +0x34),
// CDefClassBase::GetSubDef<CCreatureNavigationDef> @ 0x006CD2F0 (on the creature's +0x70), CThing::GetPos @ 0x004C73D0
// (twice), CAIStateGroupBase::AIAction_MinionWander @ 0x0097F870, AIAction_MinionIdle @ 0x0097FA00 (twice),
// AIAction_MoveToPosProximity @ 0x0097E890, AIAction_DoNothing @ 0x0097E200, Terminate @ 0x008FCF40 (twice).
// Shape: the presence bit is bound to a const reference (frame byte, later reused by the `reached` flag); the navigation
// def is copied out of its out slot into a holder (kept in edi, the slot reused for the radius) whose inline dtor releases
// it (no null test on the paths that already read AvoidDynamicObstacles); the state-4 centre comes from a by-value getter
// (temporary copy) chosen against the copied start position; `reached` is a function-scope bool assigned false inside the
// move arm (an initialised block local is stored after the address lea instead of after the first push).
// Layout: members named from Ego_r.pdb (WanderCentrePoint
// +0x14, WanderMaxDistance +0x24, ScriptingStateGroup +0x38; AvoidDynamicObstacles +0x34).
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONIDLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWANDER
#define FABLE_RETAIL_CTCAISCRATCHPAD_GETWANDERCENTREPOINT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionWander.h"

void CAIStateGroup_MinionWander::Update()
{
    CTCAIScratchpad* scratchpad;
    GetCreature().GetTC(&scratchpad);
    CDefPointer<const CCreatureNavigationDef> navigation_def;
    GetCreature().PeekBaseDef().GetSubDef(&navigation_def);
    C3DVector start = GetCreature().GetPos();
    bool reached;
    do {
        if (AIAction_MinionWander(AI_MOVEMENT_WALKING, 0) != 2)
            return;
        if (AIAction_MinionIdle() != 2)
            return;
        C3DVector centre = scratchpad->ScriptingStateGroup == ESSG_WANDER_NEAR ? scratchpad->GetWanderCentrePoint() : start;
        float radius = scratchpad->ScriptingStateGroup == ESSG_WANDER_NEAR ? scratchpad->WanderMaxDistance : 10.0f;
        float distance_squared;
        {
            const C3DVector& pos = GetCreature().GetPos();
            float dx = pos.X - centre.X;
            float dy = pos.Y - centre.Y;
            distance_squared = dy * dy + dx * dx;
        }
        float radius_squared = radius * radius;
        if (!(distance_squared < radius_squared)) {
            reached = false;
            if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, centre, radius, reached, AI_MOVEMENT_WALKING, true, false, navigation_def->AvoidDynamicObstacles, 0, true, 0.0f) != 2) {
                Terminate();
                return;
            }
            if (AIAction_MinionIdle() != 2) {
                Terminate();
                return;
            }
        }
    } while (AIAction_DoNothing() == 4);
}
