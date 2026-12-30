// CVillageTaskSecuritySweep::RemoveThingFromTask(const CThing& thing, bool& stillValid) -- when the thing is the assigned creature, clear the pointer and report the task as no longer valid
// Leaf: ?RemoveThingFromTask@CVillageTaskSecuritySweep@@UAEXABVCThing@@AA_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00860E70, length 88 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer GetPItem @ 0x00A01B50, ctor @ 0x00A01B10, SetPItem @ 0x00A01B90, dtor @ 0x00A01C10.
// Shape: the member's address formed once in esi (`lea esi,[ecx+8]`) and reused for the compare and the SetPItem; the
// assignment is `CreatureAssignedToTask = 0;` through a CIntelligentPointer<const CThing> temporary (vtable 0x01237F1C), then the flag.
// Member names from CVillageTaskSecuritySweep.h (CreatureAssignedToTask +0x08).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"

void CVillageTaskSecuritySweep::RemoveThingFromTask(const CThing& thing, bool& still_valid)
{
    if (CreatureAssignedToTask.Get() == &thing) {
        CreatureAssignedToTask = 0;
        still_valid = false;
    }
}
