// CMainGameComponent::ValidateDefinitions() -- empty in retail
// Leaf: ?ValidateDefinitions@CMainGameComponent@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415E84.
// Name: by place: both PDBs; Ego_r has OnPreDeviceReset, ValidateDefinitions (1 byte) and GFLogMemoryUse back to back, and retail has 0x00415E83, this byte and 0x00415E85 with no gap.
#define FABLE_RETAIL_CMAINGAMECOMPONENT_VALIDATEDEFINITIONS
#include "engine/CMainGameComponent.h"

void CMainGameComponent::ValidateDefinitions()
{
}
