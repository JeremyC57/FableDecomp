//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CVillageTaskPickCrops::IsCreatureAssignedToTask @ 0x0065ef72
//   add ecx,0x10; call helper; sub eax,[esp+4]; neg;sbb;inc; ret 4
//   Return whether the current assignee (helper over the +0x10 subobject) equals arg.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0065ef72 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsCreatureAssignedToTask@CVillageTaskPickCrops@@UBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inferred: FableWin fInlSpec, shared task header.
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS_ASSIGNMENT_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "engine/CThing.h"
#include "engine/CVillageTaskPickCrops.h"

namespace {
template<class Task> struct AssignmentQuery {
    static bool Test(const Task& task, const CThing& creature)
    {
        return task.Task::IsCreatureAssignedToTask(creature);
    }
};
template struct AssignmentQuery<CVillageTaskPickCrops>;
}
