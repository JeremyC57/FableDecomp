// Behaviour test for CThingFilter_IsUnconscious::operator() (0x006A73E0): portable model of the row (always false, the thing is not read).
#include <cstdio>
class CThingModel { public: int pad; };
class CThingFilter_IsUnconscious { public: bool operator()(const CThingModel& thing) const; };
bool CThingFilter_IsUnconscious::operator()(const CThingModel& thing) const
{
    return false;
}
int main()
{
    CThingModel t; t.pad = 0; CThingFilter_IsUnconscious f;
    if (!f(t)) { std::printf("AUTO_TINY_006a73e0_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_006a73e0_TEST FAIL\n");
    return 1;
}
