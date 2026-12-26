// CVillageTaskSecuritySweep::AssignCreatureToTask(const CThing&) -- the creature becomes the one assigned to the task
// Leaf: ?AssignCreatureToTask@CVillageTaskSecuritySweep@@UAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00860E20, 71 bytes, `ret 4`, slot 8 of the class table 0x0125A868.
// The assignment goes through a temporary CIntelligentPointer<const CThing> (table 0x01237F1C): constructor 0x00A01B10, SetPItem 0x00A01B90,
//   GetPItem 0x00A01B50, SetPItem on the member at +0x8, destructor 0x00A01C10.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"

void CVillageTaskSecuritySweep::AssignCreatureToTask(const CThing& creature)
{
    CreatureAssignedToTask = &creature;
}
