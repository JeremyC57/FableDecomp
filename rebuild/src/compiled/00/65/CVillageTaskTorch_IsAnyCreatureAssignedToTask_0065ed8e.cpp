// CVillageTaskTorch::IsAnyCreatureAssignedToTask() const -- a creature is assigned to the task
// Leaf: ?IsAnyCreatureAssignedToTask@CVillageTaskTorch@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065ED8E, 15 bytes, slot 9 of the class table 0x0125A8AC.
// Retail bytes:  add ecx,10h ; call CBaseIntelligentPointer::GetPItem 0x00A01B50 ; neg eax ; sbb eax,eax ; neg eax ; ret
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVILLAGETASKTORCH
#define FABLE_RETAIL_CVILLAGETASKTORCH_VIRTUAL_ISANY
#include "engine/CVillageTaskTorch.h"

bool CVillageTaskTorch::IsAnyCreatureAssignedToTask() const
{
    return CreatureAssignedToTask.GetPItem() != 0;
}
