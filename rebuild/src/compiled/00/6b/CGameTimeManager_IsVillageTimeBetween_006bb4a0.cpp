// Leaf: ?IsVillageTimeBetween@CGameTimeManager@@QBE_NJJ@Z
// Flags: /O2 /Oy /W3
// Ego_r 006F6CD0, FableWin 02460A00. Uses VillageTime at +1C.
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"
#include "fable_assert.h"

inline float CGameTimeManager::GetTimeFrom24HourClock(long time) const
{
    float new_time = ((time / 100) / 24.0f);
    new_time += ((time % 100) / 60.0f) / 24.0f;
    return new_time;
}

bool CGameTimeManager::IsVillageTimeBetween(long start, long end) const
{
    FABLE_RETAIL_ASSERT(VillageTime >= 0.0f && VillageTime < 1.0f);
    if (start < end) {
        if (VillageTime >= GetTimeFrom24HourClock(start) && VillageTime < GetTimeFrom24HourClock(end))
            return true;
    } else {
        if ((VillageTime >= GetTimeFrom24HourClock(start) && VillageTime < 1.0f) ||
            (VillageTime >= 0.0f && VillageTime < GetTimeFrom24HourClock(end)))
            return true;
    }
    return false;
}
