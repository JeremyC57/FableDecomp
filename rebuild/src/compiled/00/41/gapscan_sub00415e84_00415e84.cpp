// CMainGameComponent::ValidateDefinitions() -- empty in retail
// Leaf: ?ValidateDefinitions@CMainGameComponent@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415E84.
// Name: by place: both PDBs; Ego_r has OnPreDeviceReset, ValidateDefinitions (1 byte) and GFLogMemoryUse back to back, and retail has 0x00415E83, this byte and 0x00415E85 with no gap.
// Size mode: 0x00415E84 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CMAINGAMECOMPONENT_VALIDATEDEFINITIONS
#include "engine/CMainGameComponent.h"

void CMainGameComponent::ValidateDefinitions()
{
}
