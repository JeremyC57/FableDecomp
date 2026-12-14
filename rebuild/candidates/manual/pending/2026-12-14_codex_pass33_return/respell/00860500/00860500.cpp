// Leaf: ?IsCreatureAssignedToTask@CVillageTaskCarryCrate@@UBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
// Both the task and its assignee use the shared engine declarations.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"

bool CVillageTaskCarryCrate::IsCreatureAssignedToTask(const CThing& creature) const
{
    return CreatureAssignedToTask == &creature;
}
