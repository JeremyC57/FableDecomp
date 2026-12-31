// Behaviour test for 0x00725B70, run on the object of the row: CTCPhysicsControlled::UpdateAdditionalImpulse() -- nothing while the game is paused; else every creature of the area but the owner goes through the first functor (position, radius, owner), then through the second (owner)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Box { long X0, Y0, X1, Y1; }; struct Vec { float X, Y, Z; }; struct First { Vec Position; float Radius; void* Owner; };
static int g_manager[64], g_tools[8]; static char g_self[0xAC], g_things[6][0x80], g_whos[6][0x60]; static void* g_nodes[6][2]; static void* g_cells[4]; static long g_level[2][5]; static void* g_cellVector[3]; static char g_map[0x34]; static void* g_maps[1]; static void* g_table[128];
static const Box g_area = { 0, 0, 2, 1 }; static int g_frees, g_mallocs;
static void Wrong() { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void* __fastcall GetArea(void* self, void*, Box* result) { CHECK(self == g_self); Log("area"); *result = g_area; return result; }
extern "C" void* __fastcall GetManager(void* self) { CHECK(self == g_self); Log("manager"); return g_manager; }
extern "C" void* __fastcall GetTools(const void* self) { CHECK(self == g_self); Log("tools"); return g_tools; }
extern "C" void __fastcall GetMaps(void* tools, void*, const Box* area, void* maps) { CHECK(tools == g_tools && maps == g_tools + 3 && !memcmp(area, &g_area, sizeof *area)); Log("maps"); }
extern "C" void* __fastcall Clip(void* tools, void*, Box* result, const void* map, const Box* area) { CHECK(tools == g_tools && map == g_map); *result = *area; return result; }
extern "C" int __fastcall IsNot(const void* const* filter, void*, const void* thing) { CHECK(*filter == g_things[0]); return *filter != thing; }
static int Index(const void* thing) { return (int)(((const char*)thing - g_things[0]) / sizeof g_things[0]); }
extern "C" void __fastcall TooClose(const First* f, void*, void* thing) { CHECK(f->Position.X == 1.5f && f->Position.Y == -2.25f && f->Position.Z == 3.0f && f->Radius == 0.75f && f->Owner == g_self); char b[16]; sprintf(b, "close%d", Index(thing)); Log(b); }
extern "C" void __fastcall Inside(void* const* f, void*, void* thing) { CHECK(*f == g_self); char b[16]; sprintf(b, "inside%d", Index(thing)); Log(b); }
extern "C" { extern const long g_layer[4]; const long g_layer[4] = { 0, 0, 0, 0 }; long g_maxLayers = 1; unsigned long g_scanned, g_search = 5, g_lookups; }
#pragma comment(linker, "/alternatename:?GetThingManager@CTCBase@@IAEAAVCThingManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetThingSearchTools@CTCPhysicsBase@@IBEABVCThingSearchTools@@XZ=@GetTools@4")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@GetMaps@16")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@Clip@20")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsNot@@QBE_NABVCThing@@@Z=@IsNot@12")
#pragma comment(linker, "/alternatename:??RCApplyAdditionalPlayerImpulseIfTooClose@@QBEXPAVCThing@@@Z=@TooClose@12")
#pragma comment(linker, "/alternatename:??RCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@QBEXPAVCThing@@@Z=@Inside@12")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_layer")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_maxLayers")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_scanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_search")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_lookups")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateAdditionalImpulse@CTCPhysicsControlled@@AAEXXZ")

int main()
{
    int i; for (i = 0; i < 128; ++i) g_table[i] = (void*)Wrong; g_table[98] = (void*)GetArea;
    for (int count = 0; count <= 6; ++count) for (int split = 0; split <= count; ++split) for (int pause = 0; pause < 4; ++pause) {
        // the things 0 .. split-1 stand in the first cell, the rest in the second; 0 is the owner, 3 is no creature
        memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 0) = g_table; At<void*>(g_self, 4) = g_things[0]; At<Vec>(g_self, 0xC).X = 1.5f; At<Vec>(g_self, 0xC).Y = -2.25f; At<Vec>(g_self, 0xC).Z = 3.0f; At<float>(g_self, 0x34) = 0.75f;
        memset(g_manager, 0x5A, sizeof g_manager); At<char>(g_manager, 0x54) = (char)(pause & 1); At<char>(g_manager, 0x55) = (char)(pause >> 1);
        for (i = 0; i < 6; ++i) { At<unsigned long>(g_things[i], 0x6C) = i == 3 ? 7 : 0x1F; At<void*>(g_whos[i], 4) = g_things[i]; At<unsigned long>(g_whos[i], 0x4C) = 0; g_nodes[i][0] = g_whos[i]; g_nodes[i][1] = i + 1 < count && i + 1 != split ? g_nodes[i + 1] : 0; }
        g_cells[0] = split ? g_nodes[0] : 0; g_cells[1] = split < count ? g_nodes[split] : 0; g_level[0][1] = 2; g_cellVector[0] = g_cells; At<void*>(g_map, 4) = g_level; At<void*>(g_map, 0x14) = g_cellVector; g_maps[0] = g_map; g_tools[3] = (int)g_maps; g_tools[4] = g_tools[5] = (int)(g_maps + 1);
        char was[sizeof g_self]; memcpy(was, g_self, sizeof was); char want[512]; strcpy(want, "manager "); if (!(pause & 1)) strcat(want, "manager ");
        if (!pause) { strcat(want, "area tools maps "); for (int k = 0; k < 2; ++k) for (i = 1; i < count; ++i) if (i != 3) sprintf(want + strlen(want), k ? "inside%d " : "close%d ", i); }
        Function(g_self); EXPECT(want); CHECK(!memcmp(was, g_self, sizeof was)); g_tools[4] = g_tools[5] = 0;
    }
    printf(g_fails ? "00725b70_TEST FAIL\n" : "00725b70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
