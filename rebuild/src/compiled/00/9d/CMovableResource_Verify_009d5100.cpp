// CMovableResource::Verify() const -- returns 123
// Leaf: ?Verify@CMovableResource@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5100.
// Identity: slot 3 of vftable 0x0129B860, RTTI .?AVCMovableResource@@.
// Name: the spelling is in Ego_r.pdb and FableWin.pdb. Was the stand-in ?CMovableResource_Verify@@YIHXZ (GEN5, 2026-12-22, kit GEN_GDEL_2).
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"

unsigned long CMovableResource::Verify() const
{
    return 123;
}
