// Links the row object: CCreatureActionBase::GetPercentageComplete; the delay comes from slot 6 of the object's table, asked twice.
#include <stdio.h>
#include <string.h>
class CCreatureActionBase { public: float GetPercentageComplete() const; };
static long g_calls, g_delay, g_step;
static const void* g_this;
static int g_wrong;
struct Slots {
    virtual long v0() { ++g_wrong; return 1; } virtual long v1() { ++g_wrong; return 2; } virtual long v2() { ++g_wrong; return 3; }
    virtual long v3() { ++g_wrong; return 4; } virtual long v4() { ++g_wrong; return 5; } virtual long v5() { ++g_wrong; return 6; }
    virtual long v6() { ++g_calls; g_this = this; long d = g_delay; g_delay += g_step; return d; }
    virtual long v7() { ++g_wrong; return 8; }
    long words[24];
};
#define CHECK(x) if (!(x)) { printf("006925e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Slots action;
    for (int i = 0; i < 24; ++i) action.words[i] = 1000 + 37 * i;
    long* at = (long*)&action;
    at[4] = 110; at[7] = 60; at[18] = 10; g_delay = 20; g_step = 0;            // (60 - 10 - 20) / (110 - 10 - 20)
    float part = ((const CCreatureActionBase*)&action)->GetPercentageComplete();
    CHECK(part == 0.375f && g_calls == 2 && g_wrong == 0 && g_this == &action)
    g_delay = 0; g_step = 4;                                                   // the first call belongs to the divisor
    at[4] = 26; at[7] = 22;                                                    // (22 - 10 - 4) / (26 - 10 - 0)
    part = ((const CCreatureActionBase*)&action)->GetPercentageComplete();
    CHECK(part == 0.5f && g_calls == 4)
    CHECK(at[4] == 26 && at[7] == 22 && at[18] == 10)
    printf("006925e0_TEST PASS\n");
    return 0;
}
