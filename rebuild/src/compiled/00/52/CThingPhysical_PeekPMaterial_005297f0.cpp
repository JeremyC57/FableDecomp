// CThingPhysical::PeekPMaterial() const -- a physical thing has no material by default: returns a null CDefPointer<const CMaterialDef>
// Leaf: ?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005297F0, 13 bytes: `mov eax,[esp+4] ; mov dword ptr [eax],0 ; ret 4` (the by-value
// CDefPointer is built in the caller's hidden return slot, which is also returned in eax). CThingPhysical vftable 0x01244E84 slot 58.
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade): respelled from the stand-in `?PeekPMaterial@CThingPhysical@@QAEXPAJ@Z`
// (out-pointer model) to Ego_r.pdb (0x005326C0) + FableWin.pdb (0x01D3ED20) ?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ,
// the public const virtual engine/CThingPhysical.h declares under FABLE_RETAIL_CTHING_ORIGINAL_VTABLE.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThingPhysical.h"

CDefPointer<CMaterialDef const> CThingPhysical::PeekPMaterial() const
{
    return CDefPointer<CMaterialDef const>();
}
