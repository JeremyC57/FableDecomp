// Retail: 006BB390..006BB498 inclusive. The next seven bytes are padding.
// Leaf: ?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"
#include "fable_assert.h"

inline float CGameTimeManager::GetTimeFrom24HourClock(long time) const
{
    float new_time = ((time / 100) / 24.0f);
    new_time += ((time % 100) / 60.0f) / 24.0f;
    return new_time;
}

bool CGameTimeManager::IsTimeBetween(long time1, long time2) const
{
    FABLE_RETAIL_ASSERT(Time >= 0.0f && Time < 1.0f);
    if (time1 < time2) {
        if (Time >= GetTimeFrom24HourClock(time1) && Time < GetTimeFrom24HourClock(time2))
            return true;
    } else {
        if ((Time >= GetTimeFrom24HourClock(time1) && Time < 1.0f) ||
            (Time >= 0.0f && Time < GetTimeFrom24HourClock(time2)))
            return true;
    }
    return false;
}
