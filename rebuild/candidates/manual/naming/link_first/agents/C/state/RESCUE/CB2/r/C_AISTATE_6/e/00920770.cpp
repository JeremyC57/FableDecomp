// Leaf: ?Update@CAIStateGroup_CreatureIdleUnderground@@MAEXXZ
// CAIStateGroup_CreatureIdleUnderground::Update()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00920770, length 23 bytes.
// Callees: CAIStateGroupBase::AIAction_DoNothing @ 0x0097E200 (returns EAIActionReturn),
// CAIStateGroupBase::Terminate @ 0x008FCF40 (sets Terminated at +0x10; tail-called).
// Spins the idle action while it reports AIACTION_RUNNING (4), then terminates the group.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureIdleUnderground.h"

void CAIStateGroup_CreatureIdleUnderground::Update()
{
    while (AIAction_DoNothing() == AI_ACTION_IN_PROGRESS) {
    }
    Terminate();
}
