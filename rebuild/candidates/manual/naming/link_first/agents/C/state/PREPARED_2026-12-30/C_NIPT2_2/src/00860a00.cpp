// CVillageTaskPatrol::AssignCreatureToTask(const CThing& creature) -- unlock the task and point CreatureAssignedToTask at the creature
// Leaf: ?AssignCreatureToTask@CVillageTaskPatrol@@UAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00860A00, length 75 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: `TaskLocked = false;` first, then `CreatureAssignedToTask = &creature;`, which goes through a CIntelligentPointer<const CThing>
//   temporary (vtable 0x01237F1C; SetPItem(other.GetPItem())) and its out-of-line base destructor.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKPATROL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CVillageTaskPatrol.h"

void CVillageTaskPatrol::AssignCreatureToTask(const CThing& creature)
{
    TaskLocked = false;
    CreatureAssignedToTask = &creature;
}
