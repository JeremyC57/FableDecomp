// Behaviour test for NUISystem::CComponentContainer::AddTextLine 0x00546320, linked with the row's object. A text component is created from its template, gets a window only if the
// indent is not 0, then its text, and the colour goes into its state 0. Without a sprite it is added to the container itself; with one, a sprite component gets the graphic index,
// the text moves to its width + 4, and both go into a container of their own, which is added in place of the text. Every counted pointer is let go in the end: a component that nobody keeps is destroyed once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning(disable: 4005 4273 4565)

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SState { unsigned long changeFlag; long changeType; float x, y, zoomX, zoomY; unsigned long colour; float update; bool linear; };              // CUIState
struct SNode { long colour; SNode* parent; SNode* left; SNode* right; unsigned long key; SState state; };                                             // node of map<unsigned long, CUIState>
struct SMap { SNode* header; unsigned long count; char compare; };
struct SComponent { void** table; const char* name; int destroyed; SMap states; SNode nodes[4]; };
static int g_faults; static char g_log[1024]; static char g_pool[8][16]; static int g_live[8], g_news, g_strings; static SComponent g_made[3]; static int g_count; static SPointer g_kept[4]; static int g_keptCount; static bool g_keep;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static void Log(const char* text) { if (strlen(g_log) + strlen(text) + 2 < sizeof g_log) { strcat(g_log, text); strcat(g_log, ";"); } else Check(false, "the log is full"); }
void* __cdecl operator new(size_t size) { if (g_news == 8 || size != 12) { Check(false, "operator new"); exit(1); } g_live[g_news] = 1; memset(g_pool[g_news], 0x5a, 16); return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0;
}
static char g_manager[4]; static wchar_t g_text[4];                                               // the test passes the text on by address only
static SComponent* Known(void* self) { for (int i = 0; i < g_count; ++i) if (self == &g_made[i]) return &g_made[i]; Check(false, "a component that was not created"); exit(1); return 0; }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(flag == 1, "slot 0"); ++Known(self)->destroyed; return self; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* g_table[3][160]; static void* g_ownTable[160]; static SComponent g_container;
static void MakeStates(SComponent& c)                                                             // a tree with the keys 0, 2 and 7: state 0 is the left child of the root
{
    memset(c.nodes, 0, sizeof c.nodes); SNode* h = &c.nodes[0]; SNode* zero = &c.nodes[1]; SNode* two = &c.nodes[2]; SNode* seven = &c.nodes[3]; c.states.header = h; c.states.count = 3;
    h->parent = two; h->left = zero; h->right = seven; two->parent = h; two->left = zero; two->right = seven; two->key = 2; zero->parent = two; seven->parent = two; seven->key = 7;
    for (int i = 0; i < 4; ++i) memset(&c.nodes[i].state, 0x11, sizeof(SState));
}
extern "C" void* __fastcall Instance() { return g_manager; }
static const void* g_names[16];                                                                   // where the names that are alive stand
static void Gone(const void* name) { int i = 0; while (i < g_strings && g_names[i] != name) ++i; Check(i < g_strings, "a name that is not alive is destroyed"); if (i < g_strings) g_names[i] = g_names[--g_strings]; }
extern "C" void* __fastcall StringMake(void* self, int, const char* text, long length) { Check(length == -1, "the length of a name"); *(const char**)self = text; Check(g_strings < 16, "too many names"); if (g_strings < 16) g_names[g_strings++] = self; return self; }
extern "C" void __fastcall StringDrop(void* self) { Gone(self); *(const char**)self = 0; }
extern "C" void* __fastcall Create(void* self, int, const char* const* name, unsigned char flag)
{
    Check(self == g_manager && flag == 0 && g_count < 3, "CreateComponent"); if (g_count == 3) exit(1);
    int kind = !strcmp(*name, "UI_TEXT_INSIDE_CONTAINER_TEMPLATE") ? 0 : !strcmp(*name, "UI_TEXT_SPRITE_CONTAINER_SPRITE") ? 1 : !strcmp(*name, "UI_TEXT_SPRITE_CONTAINER") ? 2 : 3;
    Check(kind == g_count, "the name of the component"); SComponent& c = g_made[g_count++]; c.table = g_table[kind]; c.name = kind == 0 ? "text" : kind == 1 ? "sprite" : "box"; c.destroyed = 0; MakeStates(c);
    Log("create"); return &c;
}
static void __fastcall SetTextWindow(void* self, int, const float* box) { char t[80]; sprintf(t, "%s window %.9g %.9g %.9g %.9g", Known(self)->name, box[0], box[1], box[2], box[3]); Log(t); }
static void __fastcall SetValue(void* self, int, const void* text, unsigned char a, unsigned char b) { Check(text == g_text && a == 1 && b == 1, "SetValue"); Known(self); Log("value"); }
static SMap* __fastcall GetStates(void* self) { return &Known(self)->states; }
static unsigned long g_width;
static void __fastcall SetGraphicIndex(void* self, int, unsigned long index) { char t[40]; sprintf(t, "%s graphic %lu", Known(self)->name, index); Log(t); }
static unsigned long __fastcall GetWidth(void* self) { Known(self); Log("width"); return g_width; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    char t[60]; const char* to = self == &g_container ? "own" : Known(self)->name; SComponent* c = Known(child->data); sprintf(t, "%s into %s", c->name, to); Log(t);
    Check(child->info != 0 && child->info->references >= 1 && child->info->data == c && g_keptCount < 4, "the counted pointer"); if (!g_keep) return; g_kept[g_keptCount] = *child; ++g_kept[g_keptCount++].info->references;
}
extern "C" void* __fastcall NoInsert(void*, int, void*, void*, void*) { printf("FAIL a state is inserted although state 0 is there\n"); exit(1); return 0; }
extern "C" void* __fastcall NoState(void*) { return NoInsert(0, 0, 0, 0, 0); }
extern "C" void* __fastcall NoStateCopy(void*, int, const void*) { return NoInsert(0, 0, 0, 0, 0); }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDrop@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=@NoInsert@20")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=@NoState@4")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@ABV01@@Z=@NoStateCopy@12")
extern "C" void __fastcall AddTextLine(void* self, int, const void* text, unsigned long colour, unsigned long sprite, long indent);
#pragma comment(linker, "/alternatename:@AddTextLine@24=?AddTextLine@CComponentContainer@NUISystem@@UAEXABVCWideString@@VCRGBColour@@KJ@Z")

static bool Untouched(const SState& state, bool colour, bool position)
{
    static SState mark; memset(&mark, 0x11, sizeof mark); SState copy = state; if (colour) copy.colour = mark.colour; if (position) { copy.x = mark.x; copy.y = mark.y; } return !memcmp(&copy, &mark, sizeof mark);
}
static void Run(unsigned long colour, unsigned long sprite, long indent, unsigned long width, bool keep, const char* log)   // keep: the parents hold what they are given
{
    g_log[0] = 0; g_count = g_news = g_strings = g_keptCount = 0; g_width = width; g_keep = keep; memset(g_live, 0, sizeof g_live); int before = g_faults;
    AddTextLine(&g_container, 0, g_text, colour, sprite, indent);
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; }
    Check(g_strings == 0 && g_count == (sprite ? 3 : 1) && g_news == g_count, "the components and their names"); if (g_faults != before) return;
    const SNode* n = g_made[0].nodes; Check(n[1].state.colour == colour && Untouched(n[1].state, true, sprite != 0) && Untouched(n[2].state, false, false) && Untouched(n[3].state, false, false), "the colour of state 0");
    static float place[2]; place[0] = (float)width + 4.0f; place[1] = 4.0f; if (sprite) Check(!memcmp(&n[1].state.x, place, sizeof place), "the place of the text");
    for (int m = 1; m < g_count; ++m) for (int k = 1; k < 4; ++k) Check(Untouched(g_made[m].nodes[k].state, false, false), "the states of the others");
    for (int i = 0; i < g_count; ++i)
        if (keep) { Check(g_live[i] == 1 && ((SInfo*)g_pool[i])->references == 1 && g_made[i].destroyed == 0, "only the parent still holds the component"); }
        else Check(g_live[i] == 0 && g_made[i].destroyed == 1, "nobody keeps it: destroyed once, the count block freed once");
    for (int j = 0; j < g_keptCount; ++j) { --g_kept[j].info->references; g_kept[j].info->destroy(g_kept[j].data); Check(((SComponent*)g_kept[j].data)->destroyed == 1, "the delete function of the counted pointer"); operator delete(g_kept[j].info); }
}
int main()
{
    for (int i = 0; i < 160; ++i) g_table[0][i] = g_table[1][i] = g_table[2][i] = g_ownTable[i] = (void*)OtherSlot;
    for (int k = 0; k < 3; ++k) g_table[k][0] = (void*)Destroy;
    g_table[0][0x24c / 4] = (void*)SetTextWindow; g_table[0][0x240 / 4] = (void*)SetValue; g_table[0][0x148 / 4] = (void*)GetStates;
    g_table[1][0x244 / 4] = (void*)SetGraphicIndex; g_table[1][0x24c / 4] = (void*)GetWidth; g_table[2][0xec / 4] = (void*)AddChild; g_ownTable[0xec / 4] = (void*)AddChild; g_container.table = g_ownTable;
    Run(0xff204060UL, 0, 0, 0, true, "create;value;text into own;"); Run(0x01020304UL, 0, 250, 0, false, "create;text window 0 0 250 100;value;text into own;");
    Run(0x80112233UL, 91, 0, 32, false, "create;value;create;sprite graphic 91;width;create;sprite into box;text into box;box into own;");
    Run(0x00a0b0c0UL, 5, -3, 0x80000100UL, true, "create;text window 0 0 -3 100;value;create;sprite graphic 5;width;create;sprite into box;text into box;box into own;");
    if (g_faults) return 1;
    printf("00546320_TEST PASS\n"); return 0;
}
