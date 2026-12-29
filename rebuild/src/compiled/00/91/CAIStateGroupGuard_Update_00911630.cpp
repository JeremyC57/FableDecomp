// CAIStateGroup_Guard::Update() -- look at the loudest sound the creature can detect, then walk to within 2 units of its source and end the group
// Leaf: ?Update@CAIStateGroup_Guard@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00911630, length 218 bytes, virtual slot 12.
// Callees: CThingAICreature::PeekPLoudestDetectableSound 0x0082FEC0, CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10,
//   CAIStateGroupBase::AIAction_LookAtThing 0x0097D6F0, AIAction_MoveToThingProximity 0x0097E380, Terminate 0x008FCF40.
// The local is a CIntelligentPointer<const CThingGameObject> (table 0x0125C29C); each action takes a CIntelligentPointer<const CThing> by value (table 0x01237F1C), converted in the argument area.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingGameObject.h"

class CAIStateGroup_Guard : public CAIStateGroupBase {
public:
    virtual void Update();                                             // slot 12 0x00911630
};

void CAIStateGroup_Guard::Update()
{
    CIntelligentPointer<const CThingGameObject> target(GetCreature().PeekPLoudestDetectableSound());
    if (target.Get()) {
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, target, 0x11, 0.0027777f) == AI_ACTION_FINISHED) {
            bool arrived = false;
            if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, target, 2.0f, arrived,
                    AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == AI_ACTION_FINISHED)
                Terminate();
        }
    }
}
