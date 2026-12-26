// CVillageTaskSecuritySweep::IsTaskAvailable() const -- the task is available while no creature is assigned to it
// Leaf: ?IsTaskAvailable@CVillageTaskSecuritySweep@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00860FC0, 14 bytes, slot 4 of the class table 0x0125A868.
// Retail bytes:  add ecx,8 ; call CBaseIntelligentPointer::GetPItem 0x00A01B50 ; neg eax ; sbb eax,eax ; inc eax ; ret
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CVillageTaskSecuritySweep.h"

bool CVillageTaskSecuritySweep::IsTaskAvailable() const
{
    return CreatureAssignedToTask.GetPItem() == 0;
}
