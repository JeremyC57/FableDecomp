// Behaviour test for CTCInventoryStats::CreateTitlePC 0x005CCFFC, linked with the row's object: the title component is made from "PC_STATS_PERSONALITY_STAT_TITLE", or from
// "PC_STATS_PERSONALITY_VIEWPORT_TEXT2" when it is no stat title, gets the text (both flags true) and goes to the parent. A parent that keeps it holds the only
// reference afterwards; if the parent does not keep it, the component is destroyed once, through slot 0 of its class table with flag 1, and the count block is freed once.
#include <stdio.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
static int g_faults, g_news, g_frees, g_strings, g_created, g_values, g_destroyed, g_others; static void* g_blocks[8]; static int g_live[8];
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static char g_manager[16];
struct SComponent { void** table; int fill[15]; };
static SComponent g_component;

void* __cdecl operator new(size_t size) { static char pool[8][64]; if (g_news == 8 || size > 64) { Check(false, "operator new"); return pool[0]; } g_blocks[g_news] = pool[g_news]; g_live[g_news] = 1; return pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_blocks[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0; ++g_frees;
}
static const char* g_name;
extern "C" void* __fastcall Instance() { return g_manager; }
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != 0, "a string is destroyed twice"); self[0] = 0; --g_strings; }
extern "C" void* __fastcall Create(void* self, int, void* const* name, bool modal)
{
    Check(self == g_manager && !modal && strcmp((const char*)name[0], g_name) == 0, "CreateComponent"); ++g_created; return &g_component;
}
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(self == &g_component && flag == 1, "slot 0"); ++g_destroyed; return self; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_others; }
extern "C" void** __fastcall AssignString(void** self, int, const char* text) { Check(self[0] != 0, "a string that was not made"); self[0] = (void*)text; return self; }
static char g_text[4]; static SComponent g_parent; static bool g_keep; static SPointer g_kept; static int g_added;
static void __fastcall SetValue(void* self, int, const void* text, unsigned char a, unsigned char b) { Check(self == &g_component && text == g_text && a == 1 && b == 1 && g_added == 0, "SetValue"); ++g_values; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_component && child->info != 0 && child->info->references == 1 && child->info->data == &g_component, "AddChild"); ++g_added;
    if (g_keep) { g_kept = *child; ++g_kept.info->references; }
}

#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignString@12")
extern "C" void __fastcall MakeTitle(void* self, int, const void* text, void* parent, bool statTitle);
#pragma comment(linker, "/alternatename:@MakeTitle@20=?CreateTitlePC@CTCInventoryStats@@QAEXABVCWideString@@PAVCComponent@NUISystem@@_N@Z")

static void Run(bool statTitle, bool keep)
{
    int stats[4] = { 1, 2, 3, 4 }; g_name = statTitle ? "PC_STATS_PERSONALITY_STAT_TITLE" : "PC_STATS_PERSONALITY_VIEWPORT_TEXT2"; g_keep = keep;
    g_news = g_frees = g_created = g_values = g_destroyed = g_added = 0;
    MakeTitle(stats, 0, g_text, &g_parent, statTitle);
    Check(g_created == 1 && g_values == 1 && g_added == 1 && g_strings == 0 && g_news == 1, "number of calls");
    if (keep) Check(g_kept.info->references == 1 && g_destroyed == 0 && g_frees == 0, "the parent holds the only reference");
    else Check(g_destroyed == 1 && g_frees == 1 && g_live[0] == 0, "nobody keeps it: destroyed once, the count block freed once");
}
int main()
{
    void* table[160]; void* parentTable[160]; for (int i = 0; i < 160; ++i) table[i] = parentTable[i] = (void*)OtherSlot;
    table[0] = (void*)Destroy; table[0x240 / 4] = (void*)SetValue; parentTable[0xec / 4] = (void*)AddChild; g_component.table = table; g_parent.table = parentTable;
    Run(true, true); Run(false, true); Run(true, false); Run(false, false);
    if (g_faults || g_others) return 1;
    printf("005ccffc_TEST PASS\n"); return 0;
}
