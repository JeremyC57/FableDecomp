// CVillageTaskPickCrops::IsTaskAvailable() const -- the task is available while no creature is assigned to it
// Leaf: ?IsTaskAvailable@CVillageTaskPickCrops@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EF86, 14 bytes, slot 4 of the class table 0x0125A928.
// Retail bytes:  add ecx,10h ; call CBaseIntelligentPointer::GetPItem 0x00A01B50 ; neg eax ; sbb eax,eax ; inc eax ; ret
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "engine/CVillageTaskPickCrops.h"

bool CVillageTaskPickCrops::IsTaskAvailable() const
{
    return CreatureAssignedToTask.GetPItem() == 0;
}
