// CVillageTaskTorch::IsTaskAvailable() const -- the task is available while no creature is assigned to it
// Leaf: ?IsTaskAvailable@CVillageTaskTorch@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EDAC, 14 bytes, slot 4 of the class table 0x0125A8AC.
// Retail bytes:  add ecx,10h ; call CBaseIntelligentPointer::GetPItem 0x00A01B50 ; neg eax ; sbb eax,eax ; inc eax ; ret
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVILLAGETASKTORCH
#define FABLE_RETAIL_CVILLAGETASKTORCH_VIRTUAL_ISANY
#include "engine/CVillageTaskTorch.h"

bool CVillageTaskTorch::IsTaskAvailable() const
{
    return CreatureAssignedToTask.GetPItem() == 0;
}
