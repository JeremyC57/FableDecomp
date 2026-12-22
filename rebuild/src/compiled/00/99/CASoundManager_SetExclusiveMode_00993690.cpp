// CASoundManager::SetExclusiveMode() -- base body of a virtual function: stores the flag at +0x20
// Leaf: ?SetExclusiveMode@CASoundManager@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993690, slot 12 (+0x30) of the class table 0x0129A574.
// Name (agentSND, 2026-11-10): vtable slot 12 (+0x30); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was T::Set (gapscan_sub_00993690).
// Access letter (NE3, 2026-12-22): the function is a slot of the table, so it is virtual; the row's local struct had it as an ordinary member.
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_BASE_MEMBERS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#include "engine/CASoundManager.h"

void CASoundManager::SetExclusiveMode(bool exclusive)
{
    ExclusiveMode = exclusive;
}
