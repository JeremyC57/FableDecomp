// Behaviour test for CTCInventoryMap::GetRelativePosOnMap 0x005FB630, linked with the row's object: the bounding box of the maps 1..n-1 (map 0 is left out) is the
// extent of the world, and the result is the position times the size of the world map (UI definition) divided by that extent. Without maps nothing is written.
#include <stdio.h>
#include <string.h>

static int g_faults;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
struct SDef { void** table; long references; long fill[0x68]; };                                  // the UI definition: reference count at +4
static SDef g_def; static int g_defGone;
static void __fastcall DefGone(void* self) { Check(self == &g_def && g_def.references == 0, "slot 1 of the definition"); ++g_defGone; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_faults; }
static void* g_defTable[8] = { (void*)OtherSlot, (void*)DefGone, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot };
static char g_managers[2][4]; static char* g_current = g_managers[0]; static char* g_indexOf; static char* g_lookupIn; static bool g_switch, g_has = true;
static int g_strings, g_gets, g_indexes, g_lookups; static long g_index;
extern "C" void* __fastcall Games() { ++g_gets; return g_current; }
extern "C" long __fastcall Index(void* self, int, void* const* name, long classIndex)
{
    Check(self == g_indexOf && classIndex == 1 && strcmp((const char*)name[0], "UI_MISC_THINGS_DEF") == 0, "GetGlobalIndexFromClassIndex"); ++g_indexes;
    if (g_switch) g_current = g_managers[1];
    return g_index;
}
extern "C" SDef** __fastcall Lookup(void* self, int, SDef** result, long index)
{
    Check(self == g_lookupIn && index == g_index && g_strings == 0, "GetPDefFromGlobalIndex"); ++g_lookups;
    if (g_has) ++g_def.references; *result = g_has ? &g_def : 0; return result;
}
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Games@0")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@Index@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != (void*)-1, "a string is destroyed twice"); self[0] = (void*)-1; --g_strings; }   // the slot does not hold 0 afterwards
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
struct SMap { long box[4]; long fill[14]; };                                                     // CMapInfo: 72 bytes, the box first
struct SWorldMap { long fill[8]; SMap* first; SMap* last; };                                       // the maps at +0x20
struct SWorld { void** table; };
static SWorld g_world; static SWorldMap g_worldMap; static int g_worlds; static const long* g_menu;
extern "C" const SWorld* __fastcall World(const void* self) { Check(self == g_menu, "PeekWorld"); ++g_worlds; return &g_world; }
static const SWorldMap* __fastcall Slot13(const void* self) { Check(self == &g_world, "slot 13 of the world"); return &g_worldMap; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
extern "C" void __fastcall Relative(const void* self, int, void* component, const float* position, float* relative);
#pragma comment(linker, "/alternatename:@Relative@20=?GetRelativePosOnMap@CTCInventoryMap@@IBEXPAVCComponent@NUISystem@@ABVC3DVector@@AAVC2DVector@@@Z")

static void Dirty() { long below[48]; memset(below, 0x44, sizeof(below)); }                             // the stack that the row gets does not hold 0
static void Run(const long (*boxes)[4], int count, long references, float x, float y)
{
    static SMap maps[12]; long menu[4] = { 1, 2, 3, 4 }; float position[3] = { 10.0f, 20.0f, 30.0f }, relative[3] = { -1.0f, -2.0f, -3.0f }; int i;
    for (i = 0; i < count; ++i) memcpy(maps[i].box, boxes[i], sizeof(maps[i].box));
    g_worldMap.first = maps; g_worldMap.last = maps + count; g_menu = menu; g_current = g_indexOf = g_lookupIn = g_managers[0];
    g_index = 7; g_def.references = references; g_strings = g_gets = g_indexes = g_lookups = g_defGone = g_worlds = 0;
    Dirty();
    Relative(menu, 0, 0, position, relative);
    Check(relative[0] == x && relative[1] == y && relative[2] == -3.0f, "the position on the map");
    Check(g_def.references == references && g_defGone == (references == 0) && g_strings == 0 && g_lookups == 1 && g_gets == 2, "the definition is let go");
    Check(g_worlds == (count > 0 ? 2 * count : 1), "the world is asked at every use");
    Check(position[0] == 10.0f && position[1] == 20.0f && position[2] == 30.0f && menu[0] == 1 && menu[3] == 4, "the arguments stay as they are");
    for (i = 0; i < count; ++i) Check(memcmp(maps[i].box, boxes[i], sizeof(maps[i].box)) == 0, "the maps stay as they are");
}
int main()
{
    static void* table[16]; int i; for (i = 0; i < 16; ++i) table[i] = (void*)OtherSlot; table[13] = (void*)Slot13; g_world.table = table; g_def.table = g_defTable;
    ((float*)&g_def)[0xf8 / 4] = 400.0f; ((float*)&g_def)[0xfc / 4] = 300.0f;
    static const long three[3][4] = { { -1000, -1000, 1000, 1000 }, { 0, 0, 100, 50 }, { -100, 10, 50, 150 } };       // extent 200 x 150
    static const long swapped[3][4] = { { -1000, -1000, 1000, 1000 }, { -100, 10, 50, 150 }, { 0, 0, 100, 50 } };
    static const long inside[4][4] = { { 0, 0, 1, 1 }, { -300, -200, 100, 100 }, { 0, 0, 50, 50 }, { -10, -500, 20, 0 } };  // extent 400 x 600
    static const long ten[10][4] = { { 0, 0, 1, 1 }, { 0, 0, 100, 50 }, { 0, 0, 9, 9 }, { 1, 1, 9, 9 }, { 2, 2, 9, 9 }, { 3, 3, 9, 9 }, { 4, 4, 9, 9 }, { 5, 5, 9, 9 }, { 6, 6, 9, 9 }, { -100, 10, 50, 150 } };
    Run(ten, 10, 1, 20.0f, 40.0f); Run(ten, 9, 1, 40.0f, 120.0f);
    Run(three, 3, 1, 20.0f, 40.0f); Run(swapped, 3, 0, 20.0f, 40.0f); Run(inside, 4, 1, 10.0f, 10.0f); Run(three, 2, 1, 40.0f, 120.0f); Run(three, 0, 1, -1.0f, -2.0f);
    if (g_faults) return 1;
    printf("005fb630_TEST PASS\n"); return 0;
}
