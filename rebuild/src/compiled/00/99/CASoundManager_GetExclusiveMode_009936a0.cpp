// CASoundManager::GetExclusiveMode() -- base body of a virtual function: returns the flag at +0x20
// Leaf: ?GetExclusiveMode@CASoundManager@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009936A0, slot 13 (+0x34) of the class table 0x0129A574.
// Name (agentSND, 2026-11-10): vtable slot 13 (+0x34); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was T::Get (gapscan_sub_009936a0).
// Access letter (NE3, 2026-12-22): the function is a slot of the table, so it is virtual; the row's local struct had it as an ordinary member.
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_BASE_MEMBERS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#include "engine/CASoundManager.h"

bool CASoundManager::GetExclusiveMode() const
{
    return ExclusiveMode;
}
