// CTCVillage::AddCrateTasksFromAndTo(const vector<long>& from, const vector<long>& to) -- rebuild the crate tasks: for every village marker
//   that has a crate stack whose def type is a destination, queue a put-down task per missing crate (up to 2); then for every marker whose
//   stack type is a source, queue a pick-up task per crate it holds
// Leaf: ?AddCrateTasksFromAndTo@CTCVillage@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@0@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00659C7E, 555 bytes, `ret 8`, ebp frame (size-mode unit).
// Port (kit LF2_CRATE_1, from the Codex pass 33 respell unit, 2026-12-14): the local CThing / CTCVillage / CCrateStackDef /
//   CDefinitionManager / CTCCrateStack / CVillageTaskCarryCrate / list models replaced by the shared headers. The crate stacks are the
//   village markers (CTCVillage::VillageMarkers +0x70, list<CIntelligentPointer<CThingMarker> >), the task list is CrateTasks +0x60
//   (list<CCountedPointer<CVillageTaskCarryCrate> >: clear 0x0065FF2D, push_back 0x006605A1), the task is built by the PDB constructor
//   ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z 0x0065EF94 (respelt in this kit). The old local model had a non-polymorphic task,
//   so its DeleteData<CVillageTaskCarryCrate> copy differed from retail 0x0065D2DF (a virtual deleting call); this unit no longer emits it.
// Callees: GetPItem 0x00A01B50, std::bitset<274>::test 0x00410DE0 (declared only: FABLE_RETAIL_STLP_BITSET_TEST_DECL, as retail calls it),
//   the const CVectorMap LowerBound 0x004365B0, CDefClassBase::GetSubDef<CCrateStackDef> 0x0065F7B4, CTCCrateStack::GetNumCrates
//   0x007B6660, operator new 0x00BFEA1A, CCountedPointer<CVillageTaskCarryCrate>(T*) 0x0065E33B, ReleaseData (the 5-byte destructor).
// Inline-budget: the whole unit is size-mode with no closing optimize("", on): VC7.1 compiles the end-of-unit inline instances under
//   the state at the end of the unit, which gives the PeekTC<const CTCCrateStack> copy the retail body 0x00660848 (76 bytes, frame).
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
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
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0 as in Fable.exe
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
