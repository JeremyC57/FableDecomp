// Behaviour test for 0x0081EE00: CMap::InitGameMap()
// A new game map of 0x24 bytes gets the world, the map and a copy of the size; it takes the place of the old one, whose deleting destructor runs after that. No memory leaves an empty pointer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x1E00], g_new[0x24]; static bool g_none; static void* g_table[4]; static void* g_oldmap[2]; static char g_world;
void* __cdecl operator new(unsigned int size) { CHECK(size == 0x24); Log("new"); return g_none ? 0 : g_new; }
extern "C" void* __fastcall MakeMap(void* p, void* edx, void* world, void* map, const long* init) { CHECK(p == g_new && world == &g_world && map == g_self && init[0] == 30 && init[1] == 40 && (const char*)init != g_self + 0x1D1C); Log("make"); return p; }
static void __fastcall DeleteOld(void* p, void* edx, unsigned int flags) { CHECK(p == g_oldmap && flags == 1); CHECK(At<void*>(g_self, 0x1A78) == (g_none ? 0 : g_new)); Log("delete"); }
#pragma comment(linker, "/alternatename:??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z=@MakeMap@20")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?InitGameMap@CMap@@IAEXXZ")
int main()
{
    g_table[0] = (void*)DeleteOld; g_oldmap[0] = g_table; At<void*>(g_self, 0x20) = &g_world; At<long>(g_self, 0x1D1C) = 30; At<long>(g_self, 0x1D20) = 40;
    for (int k = 0; k < 4; ++k) { g_none = (k & 1) != 0; At<void*>(g_self, 0x1A78) = k & 2 ? g_oldmap : 0; Function(g_self); char want[40]; sprintf(want, "new %s%s", g_none ? "" : "make ", k & 2 ? "delete " : ""); EXPECT(want); CHECK(At<void*>(g_self, 0x1A78) == (g_none ? 0 : g_new)); }
    printf(g_fails ? "0081ee00_TEST FAIL\n" : "0081ee00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
