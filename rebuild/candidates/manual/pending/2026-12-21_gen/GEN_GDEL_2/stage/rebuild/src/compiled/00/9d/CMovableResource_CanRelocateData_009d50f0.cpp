// CMovableResource::CanRelocateData(long) const -- returns true
// Leaf: ?CanRelocateData@CMovableResource@@UBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D50F0.
// Identity: slot 2 of vftable 0x0129B860, RTTI .?AVCMovableResource@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?M@C009d50f0@@QAE_NH@Z (GEN5, 2026-12-22, kit GEN_GDEL_2).
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"

bool CMovableResource::CanRelocateData(long) const
{
    return true;
}
