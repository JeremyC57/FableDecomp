// CDriverGroup::AddDriver(CDriver* driver) -- files the driver at the end of the looping list (+8) when it loops without end (loop count -1), else of the other list (+0x14), growing the list by one slot when it is full
// Leaf: ?AddDriver@CDriverGroup@@QAEXPAUCDriver@@@Z
// Naming (NE3, 2026-12-22): was CBlendOwner::AddBlend(CBlendEntry*). The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E780, 66 bytes (`ret 4`). Caller CBankProcessor::AddDriverToGroup 0x00C2E5A0 (at 0x00C2E5FE), which spells it so.
// Callees: CSoundPlayParameters::GetLoopCount 0x00C1BA90 (on the driver's play parameters at +8), the array's Grow 0x00C1E640 (thiscall, slot count).
// Shape: written as if/else with the array's inline Add in both arms: VC7.1 merges the two inlined copies behind a
//   selected list pointer (`add esi,8` / `add esi,14h`), and only the merged form gives retail's `mov ecx,esi ; push 1`
//   and the data-before-count loads (a `?:` list pointer or reference schedules both the other way). The full test is
//   `capacity - count == 0` (`mov ; sub ; jne`); the count is re-read for the increment.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CDriverGroup.h"
#include "libpk/CCustomDriver.h"

void CDriverGroup::AddDriver(CDriver* driver)
{
    if (driver->Params.GetLoopCount() == -1)
        m_loopingDrivers.Add(reinterpret_cast<CBlendEntry*>(driver));
    else
        m_otherDrivers.Add(reinterpret_cast<CBlendEntry*>(driver));
}
