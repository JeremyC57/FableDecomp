// Behaviour test for CTCInventoryMap::ConstructRegionDescriptionMapKeys 0x005FB7E0, linked with the row's object: the UI definition is looked up and let go again, the
// container component of the console or PC layout is created and given to the parent. A parent that keeps it holds the only reference afterwards; otherwise the component is
// destroyed once, through slot 0 of its class table with flag 1, and its count block is freed once.
#include <stdio.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SDef { void** table; long references; long fill[0x68]; };                                  // the UI definition: reference count at +4
struct SComponent { void** table; long fill[0x7f]; };
static int g_faults, g_news, g_frees, g_created, g_destroyed, g_defGone; static char g_pool[16][64]; static int g_live[16];
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
void* __cdecl operator new(size_t size) { if (g_news == 16 || size > 64) { Check(false, "operator new"); return g_pool[0]; } g_live[g_news] = 1; return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0; ++g_frees;
}
static char g_manager[16]; static SDef g_def; static SComponent g_component[2];
extern "C" void* __fastcall Instance() { return g_manager; }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check((self == &g_component[0] || self == &g_component[1]) && flag == 1, "slot 0"); ++g_destroyed; return self; }
static void __fastcall DefGone(void* self) { Check(self == &g_def && g_def.references == 0, "slot 1 of the definition"); ++g_defGone; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_faults; }
static void* g_table[160]; static void* g_otherTable[160]; static void* g_defTable[8];
static void MakeTables()
{
    for (int i = 0; i < 160; ++i) g_table[i] = g_otherTable[i] = (void*)OtherSlot;
    for (int k = 0; k < 8; ++k) g_defTable[k] = (void*)OtherSlot;
    g_table[0] = (void*)Destroy; g_defTable[1] = (void*)DefGone;
}
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
static int g_strings, g_wides, g_lookups, g_added; static const char* g_name; static long g_index; static bool g_keep; static SPointer g_kept; static SComponent g_parent; static char g_games[4];
extern "C" void* __fastcall Games() { return g_games; }
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != 0, "a string is destroyed twice"); self[0] = 0; --g_strings; }
extern "C" void** __fastcall MakeWide(void** self) { self[0] = g_games; ++g_wides; return self; }
extern "C" void __fastcall DropWide(void** self) { Check(self[0] == g_games, "a wide string is destroyed twice"); self[0] = 0; --g_wides; }
extern "C" long __fastcall Index(void* self, int, void* const* name, long classIndex) { Check(self == g_games && classIndex == 1 && strcmp((const char*)name[0], "UI_MISC_THINGS_DEF") == 0, "GetGlobalIndexFromClassIndex"); return g_index; }
extern "C" SDef** __fastcall Lookup(void* self, int, SDef** result, long index) { Check(self == g_games && index == g_index, "GetPDefFromGlobalIndex"); ++g_lookups; ++g_def.references; *result = &g_def; return result; }
extern "C" void* __fastcall Create(void* self, int, void* const* name, unsigned char modal) { Check(self == g_manager && modal == 0 && strcmp((const char*)name[0], g_name) == 0, "CreateComponent"); ++g_created; return &g_component[0]; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_component[0] && child->info != 0 && child->info->references == 1 && child->info->data == &g_component[0], "AddChild"); ++g_added;
    if (g_keep) { g_kept = *child; ++g_kept.info->references; }
}
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Games@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@MakeWide@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropWide@4")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@Index@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
extern "C" void __fastcall MakeKeys(void* self, int, void* parent, void* region, bool pc);
#pragma comment(linker, "/alternatename:@MakeKeys@20=?ConstructRegionDescriptionMapKeys@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@_N@Z")

static void Run(bool pc, bool keep, long index, long references)
{
    int map[4] = { 1, 2, 3, 4 }, region[4] = { 5, 6, 7, 8 }; g_name = pc ? "PC_MAP_KEYS_CONTAINER" : "UI_MAP_KEYS_CONTAINER"; g_keep = keep; g_index = index; g_def.references = references;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_lookups = g_added = 0;
    MakeKeys(map, 0, &g_parent, region, pc);
    Check(g_created == 1 && g_added == 1 && g_news == 1 && g_strings == 0 && g_wides == 0, "number of calls");
    Check(g_lookups == (index > 0) && g_def.references == references && g_defGone == (index > 0 && references == 0), "the definition is let go");
    if (keep) Check(g_kept.info->references == 1 && g_destroyed == 0 && g_frees == 0, "the parent holds the only reference");
    else Check(g_destroyed == 1 && g_frees == 1 && g_live[0] == 0, "nobody keeps it: destroyed once, the count block freed once");
    Check(map[0] == 1 && map[3] == 4 && region[0] == 5 && region[3] == 8, "the menu and the region stay as they are");
}
int main()
{
    MakeTables(); g_otherTable[0xec / 4] = (void*)AddChild; g_component[0].table = g_table; g_parent.table = g_otherTable; g_def.table = g_defTable;
    Run(true, true, 7, 1); Run(false, true, 7, 1); Run(true, false, 7, 0); Run(false, false, 0, 1);
    if (g_faults) return 1;
    printf("005fb7e0_TEST PASS\n"); return 0;
}
