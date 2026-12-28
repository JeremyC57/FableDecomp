// Behaviour test for 0x0088F480, CGameScriptInterface::ApplyScriptBrush. It links the row's object.
// The world is asked once for its world map to write to (slot 12 of its table; slot 13 is the read-only one), and that map applies the caller's own name object with the flag true.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ApplyBrush@12=?ApplyScriptBrush@CGameScriptInterface@@UBEXABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z=@Apply@16")

extern "C" void __fastcall ApplyBrush(const void* script_interface, int, const long* name);

static unsigned long g_table[40], g_world[1], g_interface[2]; static long g_worldMap, g_otherMap, g_name; static int g_asked, g_applies; static bool g_bad;
static void* __fastcall GetWorldMap(void* world) { if (world != g_world) g_bad = true; ++g_asked; return &g_worldMap; }
static void* __fastcall PeekWorldMap(void*) { return &g_otherMap; }
static void* __fastcall OtherSlot(void*) { std::printf("wrong slot\n"); std::exit(1); return 0; }
extern "C" void __fastcall Apply(void* map, int, const long* name, int use_script_time) { ++g_applies; if (map != &g_worldMap || name != &g_name || (use_script_time & 255) != 1) g_bad = true; }

int main()
{
    int i; for (i = 0; i < 40; ++i) g_table[i] = (unsigned long)OtherSlot; g_table[12] = (unsigned long)GetWorldMap; g_table[13] = (unsigned long)PeekWorldMap;
    g_world[0] = (unsigned long)g_table; g_interface[1] = (unsigned long)g_world; ApplyBrush(g_interface, 0, &g_name);
    if (g_bad || g_asked != 1 || g_applies != 1) { std::printf("asked %d, applied %d, right arguments %d\n", g_asked, g_applies, !g_bad); std::printf("0088f480_TEST FAIL\n"); return 1; }
    std::printf("0088f480_TEST PASS\n"); return 0;
}
