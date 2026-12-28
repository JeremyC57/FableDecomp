// Behaviour test for 0x005FBAA0, CTCInventoryMap::GetRelativePosOnMiniMap, linked with the row's object: the bounds of all maps of the region, the position in them with the
// shorter side scaled down, then scale, centre, frame size and offset of the mini map. Every call is written down; the copy of the region's list is freed exactly once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static char g_log[512];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 100) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
// malloc and free are the test's own; while g_watch is set they note each block.
static union { double align; unsigned char bytes[0x40000]; } g_pool; static size_t g_used = 0;
static int g_watch = 0, g_taken = 0, g_freed = 0; static size_t g_size; static void* g_block;
extern "C" void* __cdecl malloc(size_t size)
{
    void* p = g_pool.bytes + g_used; g_used += (size + 15) & ~(size_t)7; if (g_used > sizeof g_pool) return 0;
    if (g_watch) { ++g_taken; g_size = size; g_block = p; memset(p, 0xcd, size); } return p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) { if (p == g_block) ++g_freed; else Note("free of another block; "); } }
void* operator new(size_t size) { return malloc(size); }                       // for the other functions of the object
void operator delete(void* p) { free(p); }

static unsigned char g_self[0x200], g_region[0x58], g_maps[10][0x1d40], g_main[0x161d0];
static void* g_worldTable[14]; static void* g_worldMapTable[20]; static void* g_bankTable[23];
static struct { void** table; } g_world = { g_worldTable }, g_worldMap = { g_worldMapTable }, g_bank = { g_bankTable };
static unsigned long g_width, g_height;
extern "C" { void* g_component = g_main; }
extern "C" void* __fastcall World(void* self) { if (self != g_self) Note("world of another; "); return &g_world; }
extern "C" unsigned long __fastcall Graphic(void* self, int, void* region) { Note(self == g_self && region == g_region ? "graphic; " : "graphic of another; "); return 0x1234; }
static void* __fastcall WorldMap(void* self) { if (self != &g_world) Note("world map of another; "); return &g_worldMap; }
static void* __fastcall Map(void* self, int, long number) { if (self != &g_worldMap || number < 0 || number > 9) { Note("wrong map; "); number = 0; } Note("%d ", (int)number); return g_maps[number]; }
static unsigned long __fastcall Width(void* self, int, unsigned long graphic, unsigned long frame) { Note(self == &g_bank && graphic == 0x1234 && frame == 0 ? "width; " : "wrong width; "); return g_width; }
static unsigned long __fastcall Height(void* self, int, unsigned long graphic, unsigned long frame) { Note(self == &g_bank && graphic == 0x1234 && frame == 0 ? "height; " : "wrong height; "); return g_height; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z=@Graphic@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
extern "C" void __fastcall Relative(const void* self, int, void* region, const float* position, float* relative);
#pragma comment(linker, "/alternatename:@Relative@20=?GetRelativePosOnMiniMap@CTCInventoryMap@@IBEXAAVCRegion@@ABVC3DVector@@AAVC2DVector@@@Z")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:??M?$CBasicString@D@@QBE_NABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetStringAsCharArray@CDefStringTable@@QBEPBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_NotReached")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_InMap@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasInformation@@QBE_NABVCThingAICreature@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??RCThingFilter_EnemyCreature@@QBE_NABVCThing@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_NotReached")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_NotReached")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberMapIsIn@CWorldMap@@QBEJJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=_NotReached")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetNameOfRegionConnectingTo@CTCDRegionExit@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsRouteToAppearOnMinimap@CTCQuestCard@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsCore@CTCQuestCard@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionName@CTCQuestCard@@QBE?AVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetNonAutoMarkers@CMiniMapDisplay@@QBEXAAV?$list@PBVCMarkerInfo@CMiniMapDisplay@@V?$allocator@PBVCMarkerInfo@CMiniMapDisplay@@@std@@@std@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsShopKeeperAvailable@CTCShop@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsAttractedToHero@CTCWife@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsForSale@CTCBuyableHouse@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetFollowers@CTCFollowed@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=_NotReached")

static void SetMap(int number, long x, long y, long sizeX, long sizeY)
{
    memset(g_maps[number], 0x5a, sizeof g_maps[number]); long* p = (long*)g_maps[number];
    p[0x1d0c / 4] = sizeX; p[0x1d10 / 4] = sizeY; p[0x1d24 / 4] = x; p[0x1d28 / 4] = y;
}
struct SCase { const char* where; long maps[4]; int count; float scale, offsetX, offsetY; unsigned long width, height; float x, y; const char* log; float wantX, wantY; };
static bool Right(const SCase& c)
{
    long list[4]; memcpy(list, c.maps, sizeof list); void* words[3] = { list, list + c.count, list + 4 };
    memset(g_region, 0x5a, sizeof g_region); memcpy(g_region, words, 12); memcpy(g_region + 0x2c, &c.scale, 4); memcpy(g_region + 0x30, &c.offsetX, 4); memcpy(g_region + 0x34, &c.offsetY, 4);
    static unsigned char region[0x58]; memcpy(region, g_region, sizeof region); g_width = c.width; g_height = c.height;
    float position[3] = { c.x, c.y, 7.0f }, relative[4] = { 1111.0f, 2222.0f, 3333.0f, 4444.0f };
    g_log[0] = 0; g_taken = g_freed = 0; g_watch = 1; Relative(g_self, 0, g_region, position, relative + 1); g_watch = 0;
    if (strcmp(g_log, c.log)) { printf("FAIL %s: calls '%s', wanted '%s'\n", c.where, g_log, c.log); return false; }
    if (relative[1] != c.wantX || relative[2] != c.wantY) { printf("FAIL %s: %g %g, wanted %g %g\n", c.where, relative[1], relative[2], c.wantX, c.wantY); return false; }
    if (relative[0] != 1111.0f || relative[3] != 4444.0f || position[0] != c.x || position[1] != c.y || position[2] != 7.0f || memcmp(region, g_region, sizeof region) || memcmp(list, c.maps, sizeof list))
        { printf("FAIL %s: something else was changed\n", c.where); return false; }
    if (g_taken != 1 || g_freed != 1 || g_size != 4u * c.count) { printf("FAIL %s: %d blocks taken, %d freed, %u bytes\n", c.where, g_taken, g_freed, (unsigned)g_size); return false; }
    return true;
}

int main()
{
    g_worldTable[13] = (void*)WorldMap; g_worldMapTable[19] = (void*)Map; g_bankTable[21] = (void*)Width; g_bankTable[22] = (void*)Height;
    void* bank = &g_bank; memcpy(g_main + 0x161c8, &bank, 4);
    SetMap(3, 0, 0, 100, 50); SetMap(5, 100, -50, 100, 100); SetMap(1, 10, 20, 50, 100); SetMap(2, 0, 0, 10, 10);
    SetMap(4, 40, 40, 8, 8); SetMap(6, 0, 60, 16, 4); SetMap(7, 60, -36, 68, 10); SetMap(0, 50, 50, 2, 42);
    SetMap(8, 0, 0, 16, 16); SetMap(9, 0, 48, 16, 16);
    static const SCase cases[] = {
        // bounds 0,-50 to 200,50: X 50/200, Y 50/100 halved
        { "two maps, wide", { 3, 5 }, 2, 2.0f, 10.0f, -4.0f, 256, 128, 50.0f, 0.0f, "3 3 3 5 graphic; width; graphic; height; ", 20.0f, 120.0f },
        { "the same in the other order", { 5, 3 }, 2, 2.0f, 10.0f, -4.0f, 256, 128, 50.0f, 0.0f, "5 5 5 3 graphic; width; graphic; height; ", 20.0f, 120.0f },
        // one map of 50 to 100: X 25/50 halved, Y 50/100
        { "one map, tall", { 1 }, 1, 1.0f, 0.0f, 0.0f, 256, 128, 35.0f, 70.0f, "1 1 1 graphic; width; graphic; height; ", -64.0f, 0.0f },
        // bounds 0,-36 to 128,92, each side from another map
        { "four maps, square", { 4, 6, 7, 0 }, 4, 1.5f, 2.0f, 4.0f, 64, 32, 32.0f, 28.0f, "4 4 4 6 7 0 graphic; width; graphic; height; ", -5.0f, 14.0f },
        // bounds 0,0 to 16,64: X 8/16 quartered, Y 16/64
        { "two maps, tall", { 8, 9 }, 2, 2.0f, 0.0f, 0.0f, 64, 32, 8.0f, 16.0f, "8 8 8 9 graphic; width; graphic; height; ", -16.0f, 32.0f },
        { "a frame wider than a long", { 2 }, 1, 1.0f, 0.0f, 0.0f, 0x80000000UL, 2, 10.0f, 0.0f, "2 2 2 graphic; width; graphic; height; ", 1073741824.0f, 1.0f },
        { "a frame higher than a long", { 2 }, 1, 1.0f, 0.0f, 0.0f, 2, 0x80000000UL, 10.0f, 0.0f, "2 2 2 graphic; width; graphic; height; ", 1.0f, 1073741824.0f },
    };
    for (int i = 0; i < (int)(sizeof cases / sizeof cases[0]); ++i) if (!Right(cases[i])) return 1;
    printf("005fbaa0_TEST PASS\n");
    return 0;
}
