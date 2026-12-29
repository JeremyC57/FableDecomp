// Behaviour test for NUISystem::CRedefinerList::Initialise 0x005566A0, linked with the row's object: the list initialises its base, notes itself as the redefiner list and,
// if the definition names a warning component, creates it, gives it to the parent, sets its parent, initialises it and hides it at its own position. Without a parent that keeps
// it the component is destroyed once, through slot 0 of its class table with flag 1; the definition is let go in every case.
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
static SComponent g_list, g_parent; static int g_step; static bool g_keep; static SPointer g_kept; extern "C" { void* g_current; }
static void Step(int from, const char* what) { Check(g_step == from, what); ++g_step; }
extern "C" void __fastcall BaseInitialise(void* self) { Check(self == &g_list && g_current == 0, "CScrollableList::Initialise"); Step(0, "the base first"); }
static SDef** __fastcall LoadDef(void* self, int, SDef** result) { Check(self == &g_list && g_current == &g_list, "LoadAndReturnDef"); Step(1, "the definition"); ++g_def.references; *result = &g_def; return result; }
extern "C" void* __fastcall Create(void* self, int, long definition) { Check(self == g_manager && definition == 77, "CreateComponent"); Step(2, "the component"); ++g_created; return &g_component[0]; }
static void* __fastcall GetParent(void* self) { Check(self == &g_list, "GetParent"); return &g_parent; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_component[0] && child->info != 0 && child->info->references == 1 && child->info->data == &g_component[0], "AddChild"); Step(3, "to the parent");
    if (g_keep) { g_kept = *child; ++g_kept.info->references; }
}
static void __fastcall SetParent(void* self, int, void* parent) { Check(self == &g_component[0] && parent == &g_parent, "SetParent"); Step(4, "the parent"); }
static void __fastcall Initialise(void* self) { Check(self == &g_component[0], "Initialise"); Step(5, "initialise"); }
static float* __fastcall GetPosition(void* self, int, float* result) { Check(self == &g_component[0], "GetPosition"); Step(6, "the position"); result[0] = 3.5f; result[1] = -2.0f; return result; }
extern "C" void __fastcall Hide(void* self, int, void* component, float a, float b, float x, float y, unsigned char flag)
{
    Check(self == &g_list && component == &g_component[0] && a == 0.0f && b == 0.0f && x == 3.5f && y == -2.0f && flag == 0, "HideComponent"); Step(7, "hide");
}
#pragma comment(linker, "/alternatename:?Initialise@CScrollableList@NUISystem@@UAEXXZ=@BaseInitialise@4")
#pragma comment(linker, "/alternatename:?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A=_g_current")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@J@Z=@Create@12")
#pragma comment(linker, "/alternatename:?HideComponent@CScrollableList@NUISystem@@IAEXPAVCComponent@2@MMVC2DVector@@E@Z=@Hide@32")
extern "C" void __fastcall InitialiseList(void* self);
#pragma comment(linker, "/alternatename:@InitialiseList@4=?Initialise@CRedefinerList@NUISystem@@UAEXXZ")

static void Run(long definition, bool keep, long references)
{
    g_def.references = references; ((long*)&g_def)[0x1a0 / 4] = definition; g_keep = keep; g_current = 0; ((void**)&g_list)[0x188 / 4] = 0;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_step = 0;
    InitialiseList(&g_list);
    Check(g_current == &g_list && g_def.references == references && g_defGone == (references == 0), "the definition is let go");
    if (!definition) { Check(g_step == 2 && g_news == 0 && ((void**)&g_list)[0x188 / 4] == 0, "no warning component"); return; }
    Check(g_step == 8 && g_news == 1 && ((void**)&g_list)[0x188 / 4] == &g_component[0], "the warning component");
    if (keep) Check(g_kept.info->references == 1 && g_destroyed == 0 && g_frees == 0, "the parent holds the only reference");
    else Check(g_destroyed == 1 && g_frees == 1 && g_live[0] == 0, "nobody keeps it: destroyed once, the count block freed once");
}
int main()
{
    MakeTables(); g_table[0xcc / 4] = (void*)SetParent; g_table[0xac / 4] = (void*)Initialise; g_table[0x40 / 4] = (void*)GetPosition;
    static void* listTable[160]; for (int i = 0; i < 160; ++i) listTable[i] = (void*)OtherSlot; listTable[0x1b0 / 4] = (void*)LoadDef; listTable[0xd0 / 4] = (void*)GetParent;
    g_otherTable[0xec / 4] = (void*)AddChild; g_component[0].table = g_table; g_parent.table = g_otherTable; g_list.table = listTable; g_def.table = g_defTable;
    Run(77, true, 1); Run(77, false, 0); Run(0, true, 1); Run(0, true, 0);
    if (g_faults) return 1;
    printf("005566a0_TEST PASS\n"); return 0;
}
