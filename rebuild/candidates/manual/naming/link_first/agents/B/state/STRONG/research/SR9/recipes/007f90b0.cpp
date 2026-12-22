// Leaf: ?PlayAnimation@CTCAnimatingObject@@QAEXABVCCharString@@J_N@Z
#define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMATIONSET_ANIMEXISTS
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
#define FABLE_RETAIL_CTCANIMATINGOBJECT_CLEARQUEUEDANIMS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAnimatingObjectDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/CTCAnimatingObject.h"

void CTCAnimatingObject::PlayAnimation(const CCharString& name, long priority, bool looping)
{
    if (Animating && priority <= CurrentAnimationPriority)
        return;
    CDefPointer<const CAnimatingObjectDef> def;
    if (GetParentThing().PeekBaseDef().GetSubDef(&def)) {
        if (def->Animation.AnimExists(name, CAnimFilterNoGroup())) {
            ClearQueuedAnims();
            const CAnimationEntry& anim = def->Animation.GetAnim(name, 0, CAnimFilterNoGroup());
            PlayAnimation(anim.BankIndex, priority, looping);
        }
    }
}
