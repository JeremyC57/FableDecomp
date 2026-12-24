// CTCAnimatingObject::PlayAnimation(const CCharString& name, long priority, bool looping) -- unless an animation of at least this priority is playing, drop the queue and play the first variant of the named animation from the object's def
// Leaf: ?PlayAnimation@CTCAnimatingObject@@QAEXABVCCharString@@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F90B0, length 174 bytes, `ret 0Ch`.
// Callees: CDefClassBase::GetSubDef<CAnimatingObjectDef> 0x007F9330, CAnimationSet::AnimExists 0x005DC2E0, CTCAnimatingObject::ClearQueuedAnims
//   0x007F8BE0, CAnimationSet::GetAnim 0x005DC340, the index overload PlayAnimation(long, long, bool) 0x007F9010, the def's virtual Destroy (slot 1).
// Identity: Ego_r.pdb ?PlayAnimation@CTCAnimatingObject@@QAEXABVCCharString@@J_N@Z. The filter temporaries are CAnimFilterNoGroup (vtable
//   0x0122FFDC); the second one's inline destructor stores the CAnimFilterBase vtable 0x0122FFCC.
// Model: the shared headers; GetSubDef's body comes from engine/CDefinitionManager.h and is the copy of its home.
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
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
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
