// CAIStateGroupBase::GetThingManager() const. FableWin at 0288D830 calls CAIBrain::GetThingManager at 0288D6C0.
// Leaf: ?GetThingManager@CAIStateGroupBase@@IBEAAVCThingManager@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETTHINGMANAGER_PASS24
#define FABLE_RETAIL_SEEK_PERCEPTION_MANAGER_PASS32
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
class CThingManager;
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

CThingManager& CAIStateGroupBase::GetThingManager() const
{
    return PBrain->GetThingManager();
}
