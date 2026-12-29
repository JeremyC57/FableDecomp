// Behaviour test for 0x006B7760: CGameMap::CGameMap(CWorld&, CMap&, const CGameMapInit&)
// The members from the arguments, no cells; a size whose product is from 0 to 0x7FFFFFFF makes that many empty cells and clears the map, any other size does not. The product is taken in 64 bits.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCGameMap@@UAEPAXI@Z=_Unused")
static char g_self[0x100]; static char* const self = g_self;
static char g_world, g_map; static unsigned long g_count;
extern "C" void* __fastcall MakeBase(void* p) { CHECK(p == g_self); Log("base"); return p; }
extern "C" void __fastcall Resize(void* p, void* edx, unsigned long count, const void* cell) { CHECK(p == g_self + 4 && cell != 0); CHECK(At<long>(g_self, 4) == 0 && At<long>(g_self, 8) == 0 && At<long>(g_self, 12) == 0); g_count = count; Log("resize"); }
extern "C" void __fastcall Clear(void* p) { CHECK(p == g_self); Log("clear"); }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCGameMapCell@@V?$allocator@VCGameMapCell@@@std@@@std@@QAEXIABVCGameMapCell@@@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?Clear@CGameMap@@AAEXXZ=@Clear@4")
extern "C" void* __fastcall Function(void* self, void* edx, void* world, void* map, const long* init);
#pragma comment(linker, "/alternatename:@Function@20=??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z")
int main()
{
    static const long size[][2] = { { 3, 5 }, { 0, 9 }, { 1, 0x7FFFFFFF }, { 2, 0x40000000 }, { 0x10000, 0x10000 }, { -3, 5 }, { -3, -5 }, { 1, -1 }, { 0x40000000, 16 }, { -0x7FFFFFFF, 2 } }; static const int made[] = { 1, 1, 1, 0, 0, 0, 1, 0, 0, 0 };
    for (int i = 0; i < 10; ++i) {
        static unsigned char want[0x100]; memset(g_self, 0xAB, 0x100); memset(want, 0xAB, 0x100); CHECK(Function(g_self, 0, &g_world, &g_map, size[i]) == g_self); EXPECT(made[i] ? "base resize clear " : "base "); if (made[i]) CHECK(g_count == (unsigned long)(size[i][0] * size[i][1]));
        CHECK(At<long>(g_self, 0) != (long)0xABABABAB); memcpy(want, g_self, 4); memset(want + 4, 0, 12); At<void*>(want, 0x10) = &g_map; At<void*>(want, 0x14) = &g_world; At<long>(want, 0x1C) = size[i][0]; At<long>(want, 0x20) = size[i][1]; CHECK(!memcmp(g_self, want, 0x100));
    }
    printf(g_fails ? "006b7760_TEST FAIL\n" : "006b7760_TEST PASS\n");
    return g_fails ? 1 : 0;
}
