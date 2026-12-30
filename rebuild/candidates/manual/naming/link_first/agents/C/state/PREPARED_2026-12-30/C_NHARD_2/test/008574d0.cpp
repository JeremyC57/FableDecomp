// Links the row's object: CCombatActionBase::SetCombatAnimation empties the list at +0xF0 and lets the creature fill it with the animations of the name.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self, int, const void* name);
#pragma comment(linker, "/alternatename:@Row@12=?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z")
static char g_self[0x100], g_creature[4], g_name[4]; static long g_list[8]; static int g_step;
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" void* __fastcall Item(const void* self) { CHECK(self == g_self + 8); CHECK(g_step++ == 0); return g_creature; }
#pragma comment(linker, "/alternatename:?GetPossibleCombatAnimations@CThingCreatureBase@@QBE_NABVCCharString@@AAV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z=@Fill@16")
extern "C" bool __fastcall Fill(const void* self, int, const void* name, long** list)
{ CHECK(self == g_creature && name == g_name && list == (long**)(g_self + 0xF0)); CHECK(g_step++ == 1); CHECK(list[0] == g_list && list[1] == g_list && list[2] == g_list + 8); list[1] = g_list + 2; return true; }
int main()
{
    int i, n;
    for (n = 0; n < 9; ++n) {
        std::memset(g_self, 0x66, sizeof g_self); for (i = 0; i < 8; ++i) g_list[i] = 50 + i; At<long*>(g_self, 0xF0) = g_list; At<long*>(g_self, 0xF4) = g_list + n; At<long*>(g_self, 0xF8) = g_list + 8; g_step = 0;
        Row(g_self, 0, g_name); CHECK(g_step == 2); CHECK(At<long*>(g_self, 0xF0) == g_list && At<long*>(g_self, 0xF4) == g_list + 2 && At<long*>(g_self, 0xF8) == g_list + 8);
        for (i = 0; i < 8; ++i) CHECK(g_list[i] == 50 + i); for (i = 0; i < 0x100; ++i) if (i < 0xF0 || i >= 0xFC) CHECK(g_self[i] == 0x66);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008574d0_TEST PASS\n");
    return 0;
}
