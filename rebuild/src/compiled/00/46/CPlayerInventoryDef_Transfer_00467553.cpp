// CPlayerInventoryDef::Transfer(CPersistContext&) -- the three slot tables, the flags and the first selected slot
// Leaf: ?Transfer@CPlayerInventoryDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00467553, 68 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb. Slot 18 of the class table 0x01235274.
// Callees: CPersistContext::TransferVector for vector<long> 0x00466A47 (three times) and for vector<bool> 0x00467597, Transfer(long&) 0x00431102.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"
#include "engine/CPersistContext.h"

void CPlayerInventoryDef::Transfer(CPersistContext& context)
{
    context.TransferVector(Slot);
    context.TransferVector(MaxInSlot);
    context.TransferVector(InitialAmount);
    context.TransferVector(IsUsable);
    context.Transfer(InitialSelectedSlot);
}
