// Links the row's object: CTCWeapon::IsProjectileWeapon tells whether the class of the weapon's definition is the projectile class (3); the counted reference that it takes goes back, and the last one destroys.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?IsProjectileWeapon@CTCWeapon@@QBE_NXZ")
static char g_self[0x10];
static long g_def[0x20]; static void* g_defTable[2]; static int g_destroyed;
static void __fastcall Destroy(void* self) { CHECK(self == g_def); ++g_destroyed; }
static void SetDef(void* self, long count) { std::memset(g_def, 0x55, sizeof g_def); g_def[0] = (long)g_defTable; g_def[1] = count; g_defTable[1] = (void*)Destroy; g_destroyed = 0; At<void*>(self, 0xC) = g_def; }
int main()
{
    long i;
    for (i = 0; i < 9; ++i) { SetDef(g_self, 3); g_def[0x2C / 4] = i; CHECK(Row(g_self) == (i == 3)); CHECK(g_def[1] == 3); CHECK(g_destroyed == 0); }
    SetDef(g_self, 0); g_def[0x2C / 4] = 3; CHECK(Row(g_self)); CHECK(g_def[1] == 0); CHECK(g_destroyed == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("005daa40_TEST PASS\n");
    return 0;
}
