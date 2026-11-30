// CResource::GetDebugMemoryInUse() const -- the resource's debug memory in use: its recorded size (ResourceSize, +0x14)
// Leaf: ?GetDebugMemoryInUse@CResource@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FBF00, `mov eax,[ecx+0x14]; ret`. Identity: slot 8 of the CResource vtable 0x012354A4 (engine/CResource.h,
//   Ego_r.pdb + FableWin.pdb ?GetDebugMemoryInUse@CResource@@UBEKXZ), the spelling the landed emitters' ??_7 tables put at this slot.
// Name (NF531, 2026-11-30, NF530-3 I1): was ?CResource_GetDebugMemoryInUse@@YIHPBE@Z on a byte pointer; now the header member, as the landed
//   slot rows 0x0042D940 / 0x009FBF10 spell their CResource members (FABLE_RETAIL_DEF_CLASS_BASE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CResource.h"
unsigned long CResource::GetDebugMemoryInUse() const
{
    return ResourceSize;
}
