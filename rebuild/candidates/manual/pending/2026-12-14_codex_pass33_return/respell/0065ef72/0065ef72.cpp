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
