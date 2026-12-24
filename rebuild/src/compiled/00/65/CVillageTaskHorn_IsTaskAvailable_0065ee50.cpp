// public: virtual bool __thiscall CVillageTaskHorn::IsTaskAvailable(void) const
// Leaf: ?IsTaskAvailable@CVillageTaskHorn@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EE50.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKHORN
#include "engine/CVillageTaskHorn.h"

bool CVillageTaskHorn::IsTaskAvailable() const
{
    return CreatureAssignedToTask.GetPItem() == 0;
}
