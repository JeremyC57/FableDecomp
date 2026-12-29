// CAIStateGroup_NonVillageGuardPatrol::Update() -- follow track nodes while AIAction_MoveToPos asks for repetition.
// Leaf: ?Update@CAIStateGroup_NonVillageGuardPatrol@@UAEXXZ
// Native: Fable.exe TLC VC7.1 @ 0x0093cb20, 306-byte body (320 including 14 bytes of int3 padding).
// Retail evidence: CurrentGuardpostThing is the 8-byte CIntelligentPointer<const CThingTrackNode> at +0x14; successor is +0xd0.
// Native callees: CBaseIntelligentPointer::{CBaseIntelligentPointer,GetPItem,SetPItem,~CBaseIntelligentPointer}
// @ 0x00a01b10/0x00a01b50/0x00a01b90/0x00a01c10; PeekPos @ 0x006a4d00;
// CAIStateGroupBase::AIAction_MoveToPos @ 0x0097ec00; PeekTrackStartNode @ 0x00836da0;
// CAIStateGroupBase::Terminate @ 0x008fcf40.
// Classes: engine/CAIStateGroup_NonVillageGuardPatrol.h, engine/CThingTrackNode.h (NextNode +0xd0, read through PeekNextNode()),
// engine/CIntelligentPointer.h; the results of the move are named in engine/fable_ai_action_enums.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_ALLOC_UNIT
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CTHINGPHYSICAL_PEEKPOS
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_PEEK_START
#define FABLE_RETAIL_CTHINGTRACKNODE_PEEK_NEXT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CThingTrackNode.h"
#include "engine/CAIStateGroup_NonVillageGuardPatrol.h"

void CAIStateGroup_NonVillageGuardPatrol::Update()
{
    bool reached = false;
    if (CurrentGuardpostThing.GetPItem() == 0)
        return;
    for (;;) {
        EAIActionReturn result = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, CurrentGuardpostThing.Get()->PeekPos(), reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f);
        if (CurrentGuardpostThing.GetPItem() != 0 && result == AI_ACTION_IN_PROGRESS)
            continue;
        if (result != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
        const CThingTrackNode* next = CurrentGuardpostThing.Get()->PeekNextNode();
        if (next == 0) {
            next = CurrentGuardpostThing.Get()->PeekTrackStartNode();
            if (next != 0)
                CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(next);
        } else {
            CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(next);
        }
        if (CurrentGuardpostThing.GetPItem() == 0)
            return;
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
