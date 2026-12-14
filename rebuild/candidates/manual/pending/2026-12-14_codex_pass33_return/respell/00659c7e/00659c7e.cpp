// Leaf: ?AddCrateTasksFromAndTo@CTCVillage@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_VILLAGE_CRATE_TASKS_PASS33
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCRATESTACKDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMarker.h"
#include "engine/CCrateStackDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCCrateStack.h"
#include "engine/CTCVillage.h"
#include "engine/CVillageTaskCarryCrate.h"
// Inline-budget: size for the two scans, then restore speed for the component lookups.
#pragma optimize("s", on)

namespace {
FABLE_FORCEINLINE bool Contains(const std::vector<long>& types, long value)
{
    for (std::vector<long>::const_iterator it = types.begin(); it != types.end(); ++it)
        if (value == *it)
            return true;
    return false;
}
}

void CTCVillage::AddCrateTasksFromAndTo(const std::vector<long>& from, const std::vector<long>& to)
{
    typedef std::list<CIntelligentPointer<CThingMarker> >::iterator Marker;
    typedef CCountedPointer<CVillageTaskCarryCrate> Task;
    CrateTasks.clear();
    Marker end = VillageMarkers.end();
    for (Marker it = VillageMarkers.begin(); it != end; ++it) {
        CThingMarker* marker = (*it).Get();
        const CTCCrateStack* stack;
        if (marker->PeekTC(&stack)) {
            CDefPointer<const CCrateStackDef> def(NULL_DEF);
            marker->PeekBaseDef().GetSubDef(&def);
            if (Contains(to, def->StackType)) {
                for (long i = 0; i < 2 - stack->GetNumCrates(); ++i)
                    CrateTasks.push_back(Task(new CVillageTaskCarryCrate(*marker, false, def->Priority)));
            }
        }
    }
    end = VillageMarkers.end();
    for (Marker it = VillageMarkers.begin(); it != end; ++it) {
        CThingMarker* marker = (*it).Get();
        const CTCCrateStack* stack;
        if (marker->PeekTC(&stack)) {
            CDefPointer<const CCrateStackDef> def(NULL_DEF);
            marker->PeekBaseDef().GetSubDef(&def);
            if (Contains(from, def->StackType)) {
                for (long i = 0; i < stack->GetNumCrates(); ++i)
                    CrateTasks.push_back(Task(new CVillageTaskCarryCrate(*marker, true, def->Priority)));
            }
        }
    }
}
#pragma optimize("", on)
