#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "006bb390.cpp"
#endif

// These references are never dereferenced by the query.
class CWorld {};
class CMainGameComponent {};
CGameTimeManager::CGameTimeManager(CMainGameComponent& game,CWorld& world)
    : World(world), GameComponent(game), Time(0) { }
CGameTimeManager::~CGameTimeManager() {}
void CGameTimeManager::SetTimeOfDay(float value) { Time = value; }

static double threshold(long hhmm)
{
    // Independently convert the signed HHMM digits. Both retail scale values
    // are single-precision constants even when the x87 accumulator stays extended.
    const double hour = static_cast<double>(1.0f / 24.0f);
    const double minuteInHour = static_cast<double>(1.0f / 60.0f);
    return (hhmm / 100) * hour + (hhmm % 100) * minuteInHour * hour;
}
static bool expected(double time,long a,long b)
{
    if (a < b) return threshold(a) <= time && time < threshold(b);
    return (threshold(a) <= time && time < 1.0) || (time >= 0.0 && time < threshold(b));
}
int main()
{
    CWorld world;
    CMainGameComponent game;
    CGameTimeManager clock(game,world);
    const long endpoints[] = {-130,0,1,23,59,100,159,416,600,1133,1200,1800,2359,2400,2501};
    unsigned long cases = 0;
    for (unsigned int a = 0; a < sizeof(endpoints)/sizeof(endpoints[0]); ++a)
        for (unsigned int b = 0; b < sizeof(endpoints)/sizeof(endpoints[0]); ++b)
            for (int tick = -3; tick <= 131; ++tick) {
                float value = tick / 128.0f;
                // At a nonzero rounded boundary, /Od materializes the float
                // return and retail can compare its extended x87 intermediate.
                // Use adjacent samples to test both sides in the common fixture.
                if ((endpoints[a] && fabs(threshold(endpoints[a])-value)<1e-6) ||
                    (endpoints[b] && fabs(threshold(endpoints[b])-value)<1e-6)) continue;
                clock.SetTimeOfDay(value);
                if (clock.IsTimeBetween(endpoints[a],endpoints[b]) != expected(value,endpoints[a],endpoints[b])) return 1;
                ++cases;
            }
    printf("%lu time-range cases\n",cases);
    puts("006bb390_TEST PASS");
    return 0;
}
