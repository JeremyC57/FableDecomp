// Links the row object: CTCBerserk::SetAnimationTime keeps the frames of the given seconds at +0x1C.
#include <stdio.h>
#include <string.h>
#include "engine/CMainGameComponent.h"
long CMainGameComponent::ConstantFPS = 3;
class CTCBerserk { public: void SetAnimationTime(float seconds); };
#define CHECK(x) if (!(x)) { printf("0078be60_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long berserk[16], before[16];
    memset(berserk, 0x5a, sizeof berserk); memcpy(before, berserk, sizeof berserk);
    ((CTCBerserk*)berserk)->SetAnimationTime(2.0f);
    CHECK(*(float*)&berserk[7] == 6.0f)
    ((CTCBerserk*)berserk)->SetAnimationTime(-0.5f);
    CHECK(*(float*)&berserk[7] == -1.5f)
    berserk[7] = before[7];
    CHECK(memcmp(berserk, before, sizeof berserk) == 0)
    printf("0078be60_TEST PASS\n");
    return 0;
}
