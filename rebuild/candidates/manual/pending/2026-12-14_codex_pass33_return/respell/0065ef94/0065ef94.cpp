// Leaf: ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z
// Flags: /O2 /Oy /W3
// Inline-budget: size optimization covers the task family. Restore speed for the 30-byte const pointer destructor.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"

CVillageTaskCarryCrate::CVillageTaskCarryCrate(CThing& stack, bool pickup, long priority)
    : PCrateStack(&stack), Pickup(pickup), Priority(priority)
{
}
#pragma optimize("", on)
