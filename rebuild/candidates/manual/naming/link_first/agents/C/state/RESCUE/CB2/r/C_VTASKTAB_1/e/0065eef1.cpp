// CVillageTaskPatrol::IsTaskAvailable() const -- the task is available while no creature is assigned to it
// Leaf: ?IsTaskAvailable@CVillageTaskPatrol@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EEF1, 14 bytes, slot 4 of the class table 0x0125A900.
// Retail bytes:  add ecx,10h ; call CBaseIntelligentPointer::GetPItem 0x00A01B50 ; neg eax ; sbb eax,eax ; inc eax ; ret
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVILLAGETASKPATROL
#include "engine/CVillageTaskPatrol.h"

bool CVillageTaskPatrol::IsTaskAvailable() const
{
    return CreatureAssignedToTask.GetPItem() == 0;
}
