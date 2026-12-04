// Leaf: ?GetCurrentStateGroupType@CAIBrain@@QBE?AW4EAIStateGroupType@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/EAIStateGroupType.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

EAIStateGroupType CAIBrain::GetCurrentStateGroupType() const
{
    if (PActiveStateGroup && !PActiveStateGroup->IsTerminated())
        return PActiveStateGroup->GetStateGroupType();
    return AI_STATE_NONE;
}
