// Behaviour test for 0x004FE510, CWorldMap::ApplyScriptedMapBrush(name, use_script_time). It links the row's object.
// The world map keeps a map from a brush's name to the number of its map. The found number picks one of the CMapInfo entries, 72 bytes each, whose map pointer is at 0x10. That map gets the
// caller's own name object and the flag. A name that is not there changes nothing. The search in the tree and CMap's function are stubs that check what they are given.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ApplyInWorld@16=?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z")
#pragma comment(linker, "/alternatename:?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z=@ApplyInMap@16")
#pragma comment(linker, "/alternatename:??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@1@ABVCCharString@@@Z=@Find@12")

#pragma comment(linker, "/alternatename:?_M_find@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@ABVCCharString@@@Z=@Find@12")   // the compiler gives the template member this second name
extern "C" void __fastcall ApplyInWorld(void* world_map, int, const long* name, int use_script_time);
struct Node { long Base[4]; long Name; long Map; };
static Node g_head, g_found; static unsigned long g_world[40]; static unsigned char g_infos[5 * 72]; static long g_maps[5]; static long g_name = 'A'; static bool g_there, g_bad; static int g_finds, g_applies, g_map, g_flag;
extern "C" void* __fastcall Find(const void* tree, int, const long* name) { if (tree != g_world + 5 || name != &g_name) g_bad = true; ++g_finds; return g_there ? &g_found : &g_head; }
extern "C" void __fastcall ApplyInMap(long* map, int, const long* name, int use_script_time) { if (name != &g_name) g_bad = true; ++g_applies; g_map = (int)(map - g_maps); g_flag = use_script_time & 255; }

static void Run(const char* what, bool there, long number, int flag)
{
    g_there = there; g_found.Name = 'A'; g_found.Map = number; g_finds = g_applies = 0; g_map = g_flag = -1; ApplyInWorld(g_world, 0, &g_name, flag);
    if (g_bad || g_finds != 1 || g_applies != (there ? 1 : 0) || (there && (g_map != number || g_flag != flag))) { std::printf("%s: %d searches, %d calls, map %d, flag %d\n", what, g_finds, g_applies, g_map, g_flag); g_bad = true; }
}

int main()
{
    std::memset(g_infos, 0xEE, sizeof(g_infos)); int i; for (i = 0; i < 5; ++i) *(long**)(g_infos + i * 72 + 0x10) = &g_maps[i];
    g_head.Map = 2; g_world[5] = (unsigned long)&g_head; g_world[8] = (unsigned long)g_infos; g_world[9] = g_world[10] = (unsigned long)(g_infos + sizeof(g_infos));
    Run("first map", true, 0, 1); Run("last map", true, 4, 1); Run("at once", true, 3, 0); Run("no such brush", false, 1, 1);
    if (g_bad) { std::printf("004fe510_TEST FAIL\n"); return 1; }
    std::printf("004fe510_TEST PASS\n"); return 0;
}
