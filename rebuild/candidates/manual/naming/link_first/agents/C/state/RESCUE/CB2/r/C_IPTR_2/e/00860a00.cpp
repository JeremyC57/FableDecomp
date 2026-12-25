// CVillageTaskPatrol::AssignCreatureToTask(const CThing& creature) -- unlock the task and point CreatureAssignedToTask at the creature
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00860A00, length 75 bytes (+ int3 padding).
// Leaf: AssignCreatureToTask
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: `TaskLocked = false` first (stored before the temporary is built), then `member = CIntelligentPointer<const CThing>(&creature)`:
// the temporary is built in the 8-byte frame (base ctor, then the argument push, the CIntelligentPointer<const CThing> vtable 0x01237F1C,
// SetPItem), the inline operator= forwards GetPItem() to the member's SetPItem, and the temporary's base destructor runs
// (the compiler-generated derived destructor stores no vtable). Member names from CVillageTaskPatrol.h.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
class CThing;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"

class CVillageTaskPatrol { public:
    virtual void v00();
    void*               m_pVillage;                 // +0x04
    CIntelligentPointer<const CThing> PatrolStart;                // +0x08
    CIntelligentPointer<const CThing> CreatureAssignedToTask;     // +0x10
    bool                TaskLocked;                 // +0x18
    virtual void AssignCreatureToTask(const CThing& creature);
};
void CVillageTaskPatrol::AssignCreatureToTask(const CThing& creature)
{
    TaskLocked = false;
    CreatureAssignedToTask = CIntelligentPointer<const CThing>(const_cast<CThing*>(&creature));
}