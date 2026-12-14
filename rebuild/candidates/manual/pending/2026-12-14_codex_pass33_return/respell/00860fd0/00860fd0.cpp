// Leaf: ?AssignCreatureToTask@CVillageTaskCarryCrate@@UAEXABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"

void CVillageTaskCarryCrate::AssignCreatureToTask(const CThing& creature)
{
    CreatureAssignedToTask = &creature;
}
