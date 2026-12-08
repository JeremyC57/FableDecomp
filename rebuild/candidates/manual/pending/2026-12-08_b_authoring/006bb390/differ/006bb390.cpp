// CGameTimeManager::IsTimeBetween(long start, long end) const
// Grade: DIFFER(259v265) -- one inline expansion ordered differently: retail computes the wrap-around arm's end clock hours-first (fild quotient ; fmul 1/24 ; fild remainder ; fmul 1/60 ; fmul 1/24) and so cross-jumps the start<end arm one fmul later; ours is minutes-first at all four sites
// Leaf: ?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BB390, 263 bytes, thiscall, `ret 8`. GetTimeFrom24HourClock is out of line at 0x006BB350 (no row; this
//   TU's copy of it is EQ) and expanded here.
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"

float CGameTimeManager::GetTimeFrom24HourClock(long clock) const
{
    float time = (clock % 100) / 60.0f;
    time /= 24.0f;
    time += (clock / 100) / 24.0f;
    return time;
}

bool CGameTimeManager::IsTimeBetween(long start, long end) const
{
    if (start < end) {
        if (Time >= GetTimeFrom24HourClock(start) && Time < GetTimeFrom24HourClock(end))
            return true;
    } else if ((Time >= GetTimeFrom24HourClock(start) && Time < 1.0f) || (Time >= 0.0f && Time < GetTimeFrom24HourClock(end)))
        return true;
    return false;
}
