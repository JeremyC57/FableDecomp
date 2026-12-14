// Flags: /O2 /Oy /W3
// Leaf: ?AttachOpinionSource@COpinionReactionManager@@QBE_NAAVCThing@@ABVCCharString@@PAPAVCTCOpinionSource@@@Z
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_NAMED_SOURCE_PASS33
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

bool COpinionReactionManager::AttachOpinionSource(CThing& owner, const CCharString& name,
    CTCOpinionSource** target) const
{
    CTCOpinionSource* local;
    if (!target)
        target = &local;
    if (!owner.GetTC(target)) {
        CCharString component("CTCOpinionSource");
        *target = static_cast<CTCOpinionSource*>(owner.AddTC(component, false, 0));
    }
    if (*target && (*target)->PushNewSourceDef(name))
        return true;
    return false;
}
