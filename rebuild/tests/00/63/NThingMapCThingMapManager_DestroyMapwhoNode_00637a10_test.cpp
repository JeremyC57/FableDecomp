// Behaviour test for 0x00637A10: NThingMap::CThingMapManager::RemoveThing(CTCMapwho&) -- the four nodes of the thing leave their cells, the flag goes and the number of things falls by one
// Nodes without a cell are left alone; a thing that is local stays as it is.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* mapwho);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveThing@CThingMapManager@NThingMap@@QAEXAAVCTCMapwho@@@Z")
static unsigned char g_manager[0x40], g_mapwho[0x60]; static long g_thing, g_cells[4]; static bool g_local;
extern "C" bool __fastcall IsLocal(const void* self) { CHECK(self == &g_thing); Log("local"); return g_local; }
extern "C" void __fastcall Remove(void* self, void*, void* cell, void* node) { char text[24]; CHECK(self == g_manager); int at = (unsigned char*)node - g_mapwho; sprintf(text, "%x", at); Log(text); CHECK(at >= 0x0C && at < 0x4C && cell == At<void*>(g_mapwho, at + 12)); }
#pragma comment(linker, "/alternatename:?IsLocal@CThing@@QBE_NXZ=@IsLocal@4")
#pragma comment(linker, "/alternatename:?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@IAEXAAVCThingMapCell@2@AAVCMapwhoNode@2@@Z=@Remove@16")
int main()
{
    char* const level = Here();
    static const int order[] = { 0x0C, 0x1C, 0x3C, 0x2C }; for (int local = 0; local < 2; ++local) for (int cells = 0; cells < 16; ++cells) for (int flag = 0; flag < 2; ++flag) { int i; char want[64]; memset(g_manager, 0x5A, sizeof g_manager); memset(g_mapwho, 0x5A, sizeof g_mapwho); At<void*>(g_mapwho, 4) = &g_thing; At<long>(g_manager, 0x2C) = 7; g_mapwho[0x50] = (unsigned char)(0xFE | flag); g_local = local != 0;
        strcpy(want, "local "); for (i = 0; i < 4; ++i) { At<void*>(g_mapwho, order[i] + 12) = cells >> i & 1 ? &g_cells[i] : 0; if (!local && cells >> i & 1) sprintf(want + strlen(want), "%x ", order[i]); }
        (Dirty(), Function(g_manager, 0, g_mapwho)); EXPECT(want); CHECK(At<long>(g_manager, 0x2C) == 7 - !local && g_mapwho[0x50] == (0xFE | (local ? flag : 0)));
    }
    CHECK(Here() == level);
    printf(g_fails ? "00637a10_TEST FAIL\n" : "00637a10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
