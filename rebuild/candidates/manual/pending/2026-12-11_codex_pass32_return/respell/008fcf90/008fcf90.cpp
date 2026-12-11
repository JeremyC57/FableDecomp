// Leaf: ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
CPlayerManager& CAIStateGroupBase::GetPlayerManager() const
{
    return *PBrain->PlayerManager;
}
