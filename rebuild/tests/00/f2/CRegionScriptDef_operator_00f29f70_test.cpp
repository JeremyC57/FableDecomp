// Behaviour test for 00f29f70 CRegionScriptDef::operator= (plain C++98 model: the parent assignment, then the four longs +0x3C..+0x48).
#include <stdio.h>
static int bad = 0, parents = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { int a; P& operator=(const P& o) { ++parents; a = o.a; return *this; } };
struct R : P { long RandomVillagerMax, RandomGuardMax, RandomBanditMax, RegionDangerLevel; };
int main(void)
{
    R s; s.a = 1; s.RandomVillagerMax = 2; s.RandomGuardMax = 3; s.RandomBanditMax = 4; s.RegionDangerLevel = 5;
    R d; d.a = 0; d.RandomVillagerMax = d.RandomGuardMax = d.RandomBanditMax = d.RegionDangerLevel = 0;
    R& r = (d = s);
    OK(&r == &d && parents == 1 && d.a == 1 && d.RandomVillagerMax == 2 && d.RandomGuardMax == 3 && d.RandomBanditMax == 4 && d.RegionDangerLevel == 5);
    if (bad) { printf("00f29f70_TEST FAIL\n"); return 1; }
    printf("00f29f70_TEST PASS\n");
    return 0;
}
