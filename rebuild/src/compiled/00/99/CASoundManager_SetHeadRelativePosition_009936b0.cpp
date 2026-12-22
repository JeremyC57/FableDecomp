// CASoundManager::SetHeadRelativePosition() -- base body of a virtual function: empty; CSoundManagerLH overrides it at 0x00A41800
// Leaf: ?SetHeadRelativePosition@CASoundManager@@UAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009936B0, slot 52 (+0xD0) of the class table 0x0129A574.
// Name (agentSND, 2026-11-10): vtable slot 52 (+0xD0); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was T::Hook (gapscan_sub_009936b0).
// Access letter (NE3, 2026-12-22): the function is a slot of the table, so it is virtual; the row's local struct had it as an ordinary member.
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_BASE_MEMBERS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#include "engine/CASoundManager.h"

void CASoundManager::SetHeadRelativePosition(const C3DVector& position)
{
}
