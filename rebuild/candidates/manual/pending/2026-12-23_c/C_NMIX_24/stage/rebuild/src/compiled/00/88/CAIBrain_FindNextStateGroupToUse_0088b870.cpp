// CAIBrain::FindNextStateGroupToUse(long priority) -- the first enabled, runnable state group whose priority is above `priority`; the list is kept in falling priority, so the walk ends at the first that is not
// Leaf: ?FindNextStateGroupToUse@CAIBrain@@AAEPAVCAIStateGroupBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088B870, 70 bytes.
// Callees: CAIStateGroupBase::IsRunnableMain 0x008FCF10.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CKeyPairCompareGreater.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroupBase.h"

CAIStateGroupBase* CAIBrain::FindNextStateGroupToUse(long priority)
{
    typedef CVectorMap<long, CAIStateGroupBase*, CKeyPairCompareGreater<long, CAIStateGroupBase*> > CStateGroups;
    for (CStateGroups::iterator it = StateGroupList.begin(); it != StateGroupList.end(); ++it) {
        CAIStateGroupBase* group = it->second;
        if ((long)group->Priority <= priority)
            return 0;
        if (group->IsRunnableMain())
            return group;
    }
    return 0;
}
