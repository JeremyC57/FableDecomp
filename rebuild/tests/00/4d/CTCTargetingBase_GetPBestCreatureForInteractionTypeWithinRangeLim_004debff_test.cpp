#include <cstdio>
// Behaviour of CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit (0x004DEBFF): constant 0.
struct CTCTargetingBase { long GetPBestCreatureForInteractionTypeWithinRangeLimit(long a0, long a1, long a2); };
long CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(long a0, long a1, long a2) { return 0; }
int main()
{
    CTCTargetingBase t;
    if (t.GetPBestCreatureForInteractionTypeWithinRangeLimit(1, 2, 3) != 0) { std::printf("004debff_TEST FAIL\n"); return 1; }
    std::printf("004debff_TEST PASS\n"); return 0;
}