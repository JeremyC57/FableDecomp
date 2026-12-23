// Behaviour test for 0x006588DC: the row's IncreaseHeroEnemyOfGuardsUntil adds the frames to the later one of the present frame and the present end.
#define private public
#define protected public
#include "../src/compiled/00/65/CTCVillage_IncreaseHeroEnemyOfGuardsUntil_006588dc.cpp"
#include <stdio.h>
#include <string.h>

static long g_now; static int g_world[4];
CWorld& CTCBase::GetWorld() const { return *(CWorld*)g_world; }
long __fastcall CWorld::GetFrame() { return g_now; }

int main()
{
    static double room[128]; CTCVillage& v = *(CTCVillage*)room;
    v.HeroEnemyOfGuardsUntil = 100; g_now = 50; v.IncreaseHeroEnemyOfGuardsUntil(10);
    bool ok = sizeof(v) <= sizeof(room) && v.HeroEnemyOfGuardsUntil == 110 && *(long*)((char*)room + 0xD4) == 110;
    g_now = 200; v.IncreaseHeroEnemyOfGuardsUntil(5);
    ok = ok && v.HeroEnemyOfGuardsUntil == 205;
    printf(ok ? "006588dc_TEST PASS\n" : "006588dc_TEST FAIL %ld\n", v.HeroEnemyOfGuardsUntil);
    return ok ? 0 : 1;
}
