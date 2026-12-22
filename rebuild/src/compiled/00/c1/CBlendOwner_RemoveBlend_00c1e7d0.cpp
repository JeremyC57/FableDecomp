// CDriverGroup::RemoveDriver(CDriver* driver) -- removes the driver from the looping list (+8) when it loops without end (loop count -1), else from the other list (+0x14)
// Leaf: ?RemoveDriver@CDriverGroup@@QAEXPAUCDriver@@@Z
// Naming (NE3, 2026-12-22): was CBlendOwner::RemoveBlend(CBlendEntry*). The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E7D0, length 38 bytes (`ret 4`). The remove counterpart of AddDriver 0x00C1E780 (same loop
//   test, same two lists); RemoveAllDrivers 0x00C1E800 calls it until both counts reach zero.
// Callees: CSoundPlayParameters::GetLoopCount 0x00C1BA90 (on the driver's play parameters at +8); CPtrArray<CBlendEntry*>::Remove 0x00C1E900.
// Shape: written as if/else: VC hoists the common `push` of the argument above the branch and merges the two Remove
//   calls, leaving only the `lea` of the list selected (a conditional expression on the list reference pushes after
//   the select).
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CDriverGroup.h"
#include "libpk/CCustomDriver.h"

void CDriverGroup::RemoveDriver(CDriver* driver)
{
    if (driver->Params.GetLoopCount() == -1)
        m_loopingDrivers.Remove(reinterpret_cast<CBlendEntry*>(driver));
    else
        m_otherDrivers.Remove(reinterpret_cast<CBlendEntry*>(driver));
}
