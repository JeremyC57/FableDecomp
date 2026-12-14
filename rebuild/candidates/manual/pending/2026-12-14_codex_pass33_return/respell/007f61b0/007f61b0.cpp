// Leaf: ?AddThingToNotAttack@CTCTargetingAI@@QAEXAAVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"

void CTCTargetingAI::AddThingToNotAttack(CThing& thing)
{
    if (IsThingValidTarget(thing))
        ThingsToNotAttack.push_back(&thing);
}
