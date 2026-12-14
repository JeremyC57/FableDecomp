// Leaf: ?IsTaskAvailable@CVillageTaskCarryCrate@@UBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"

bool CVillageTaskCarryCrate::IsTaskAvailable() const
{
    return !CreatureAssignedToTask.Get();
}
