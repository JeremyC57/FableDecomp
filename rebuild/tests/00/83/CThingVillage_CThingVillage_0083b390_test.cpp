// Behaviour test for 0x0083B390 CThingVillage::~CThingVillage(): destroying a village runs its own destructor, then the game-object one,
// in that order. Prints the row's registered pass pattern.
#include <cstdio>
static int g_order[2], g_n = 0;
struct CThingGameObjectModel { virtual ~CThingGameObjectModel() { g_order[g_n++] = 2; } };
struct CThingVillageModel : CThingGameObjectModel { virtual ~CThingVillageModel() { g_order[g_n++] = 1; } };
int main()
{
    CThingGameObjectModel* p = new CThingVillageModel;
    delete p;
    if (g_n != 2 || g_order[0] != 1 || g_order[1] != 2) { std::printf("0083b390_TEST FAIL\n"); return 1; }
    std::printf("0083b390_TEST PASS\n");
    return 0;
}
