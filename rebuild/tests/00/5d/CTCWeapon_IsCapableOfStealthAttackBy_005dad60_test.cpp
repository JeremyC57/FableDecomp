// Links the row's object: CTCWeapon::IsCapableOfStealthAttackBy: a weapon whose definition has category 0 asks IsUsableBy, every other one says no; the reference to the definition goes back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(const void* self, int, const void* thing);
#pragma comment(linker, "/alternatename:@Row@12=?IsCapableOfStealthAttackBy@CTCWeapon@@QBE_NABVCThing@@@Z")
static char g_self[0x10], g_thing[4]; static bool g_usable; static int g_asked;
static long g_def[0x20]; static void* g_defTable[2]; static int g_destroyed;
static void __fastcall Destroy(void* self) { CHECK(self == g_def); ++g_destroyed; }
static void SetDef(void* self, long count) { std::memset(g_def, 0x55, sizeof g_def); g_def[0] = (long)g_defTable; g_def[1] = count; g_defTable[1] = (void*)Destroy; g_destroyed = 0; At<void*>(self, 0xC) = g_def; }
#pragma comment(linker, "/alternatename:?IsUsableBy@CTCWeapon@@QBE_NABVCThing@@@Z=@Usable@12")
extern "C" bool __fastcall Usable(const void* self, int, const void* thing) { CHECK(self == g_self && thing == g_thing); ++g_asked; return g_usable; }
int main()
{
    long i; int u;
    for (u = 0; u < 2; ++u) for (i = -1; i < 4; ++i) {
        g_usable = u != 0; g_asked = 0; SetDef(g_self, 4); g_def[0x28 / 4] = i;
        CHECK(Row(g_self, 0, g_thing) == (i == 0 && g_usable)); CHECK(g_asked == (i == 0)); CHECK(g_def[1] == 4); CHECK(g_destroyed == 0);
    }
    SetDef(g_self, 0); g_def[0x28 / 4] = 1; CHECK(!Row(g_self, 0, g_thing)); CHECK(g_def[1] == 0); CHECK(g_destroyed == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("005dad60_TEST PASS\n");
    return 0;
}
