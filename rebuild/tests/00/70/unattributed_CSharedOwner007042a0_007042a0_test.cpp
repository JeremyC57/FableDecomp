#include <cstdio>
// Behaviour test for ??1CThingObject@@UAE@XZ (0x007042A0, agent BEH27): the compiler-generated ~CThingObject releases PDef (count drop,
// the pointee's Delete at zero, the word cleared) and then runs ~CThingGameObject.
static int g_d = 0; struct K { virtual void v() {} virtual void Delete() { g_d += 100; } long r; };
struct CDefPointerModel { K* b; ~CDefPointerModel() { if (b) { if (--b->r == 0) b->Delete(); b = 0; } } };
struct CThingGameObject { long x; ~CThingGameObject() { ++g_d; } };
struct CThingObject : CThingGameObject { CDefPointerModel PDef; long DieOffTimer; bool DiesOff; };
int main()
{
    K k; k.r = 1; { CThingObject o; o.PDef.b = &k; } if (g_d != 101) { std::printf("007042a0_TEST FAIL\n"); return 1; }
    k.r = 2; { CThingObject o; o.PDef.b = &k; } if (g_d != 102 || k.r != 1) { std::printf("007042a0_TEST FAIL\n"); return 1; }
    std::printf("007042a0_TEST PASS\n");
    return 0;
}
