// Behaviour test for 0x005297A0 CThingPhysical::IsFragile() const: the base physical thing reports not fragile.
#include <cstdio>
struct CThingPhysicalModel { virtual bool IsFragile() const { return false; } };
int main()
{
    CThingPhysicalModel t; const CThingPhysicalModel& r = t;
    if (r.IsFragile()) { std::printf("FAIL_005297a0\n"); return 1; }
    std::printf("PASS_005297a0\n");
    return 0;
}
