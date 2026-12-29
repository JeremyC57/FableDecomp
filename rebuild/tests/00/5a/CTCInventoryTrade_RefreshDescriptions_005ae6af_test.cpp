// Behaviour test for CTCInventoryTrade::RefreshDescriptions 0x005AE6AF with the row's own text (the names of the descriptions are in the unnamed namespace of the row's file, so the test is
// one file with it). Every item to buy and then every item to sell whose component has a description loses it (this instance only) and gets a new one for its item: named, added to
// the item through a counted pointer and shown in the viewport of the first component. An item without a description is left alone.
#include "../src/compiled/00/5a/CTCInventoryTrade_RefreshDescriptions_005ae6af.cpp"      // the row's own code
#include <stdio.h>
#include <stdlib.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SListNode { SListNode* next; SListNode* previous; void* value; };
struct SComponent { void** table; const char* name; int destroyed; };
struct SNode { long colour; SNode* parent; SNode* left; SNode* right; SComponent* key; long item, count; };       // node of map<CComponent*, pair<long, long> >
struct SMap { SNode* header; unsigned long count; char compare; };
static int g_faults; static char g_log[4096]; static char g_pool[8][16]; static int g_live[8], g_news; static int g_strings, g_deletions; static bool g_keep;
static SComponent g_menu = { 0, "menu", 0 }, g_view = { 0, "view", 0 }, g_parent = { 0, "parent", 0 }, g_items[6] = { { 0, "a", 0 }, { 0, "b", 0 }, { 0, "c", 0 }, { 0, "d", 0 }, { 0, "e", 0 }, { 0, "f", 0 } };
static SComponent g_old[6] = { { 0, "old a", 0 }, { 0, "old b", 0 }, { 0, "old c", 0 }, { 0, "old d", 0 }, { 0, "old e", 0 }, { 0, "old f", 0 } }, g_made[8]; static int g_count; static SPointer g_kept[8]; static int g_keptCount;
static union { char bytes[0x240]; unsigned long words[0x90]; } g_trade; static const char* const g_viewName = "UI_SCROLLING_VIEWPORT_TEXT_AREA";
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static void Log(const char* a, const char* b, const char* c) { if (strlen(g_log) + strlen(a) + strlen(b) + strlen(c) + 4 < sizeof g_log) { strcat(g_log, a); strcat(g_log, b); strcat(g_log, c); strcat(g_log, ";"); } else Check(false, "the log is full"); }
void* __cdecl operator new(size_t size) { if (g_news == 8 || size != 12) { Check(false, "operator new"); exit(1); } g_live[g_news] = 1; memset(g_pool[g_news], 0x5a, 16); return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0;
}
namespace { CCharString BUY_ITEM_DESC_STRING("BUY NAME"); CCharString SELL_ITEM_DESC_STRING("SELL NAME"); }
extern "C" void* __fastcall StringMake(void* self, int, const char* text, long length) { Check(length == -1, "the length of a name"); *(const char**)self = text; ++g_strings; return self; }
extern "C" void* __fastcall StringCopy(void* self, int, const void* other) { *(const char**)self = *(const char* const*)other; ++g_strings; return self; }
extern "C" void __fastcall StringDrop(void*) { --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDrop@4")
static SListNode* NewList() { SListNode* n = (SListNode*)malloc(sizeof(SListNode)); n->next = n->previous = n; return n; }
extern "C" void* __fastcall DeletionMake(void* self) { ((long*)self)[0] = 0x77; ((SListNode**)self)[1] = NewList(); ++g_deletions; return self; }
extern "C" void* __fastcall DeletionCopy(void* self, int, const void* other)
{
    const SListNode* h = ((SListNode* const*)other)[1]; Check(h->next == h && h->previous == h, "the list of the deletion"); ((long*)self)[0] = ((const long*)other)[0]; ((SListNode**)self)[1] = NewList(); ++g_deletions; return self;
}
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=@DeletionMake@4")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=@DeletionCopy@12")
extern "C" void* __fastcall Describe(void* self, int, long item, unsigned long count, unsigned long buy, unsigned long last)
{
    char t[60]; Check(self == &g_trade && g_count < 8, "ConstructTradeDescription"); if (g_count == 8) exit(1); sprintf(t, "%ld %lu %lu %lu", item, count, buy & 0xff, last & 0xff); Log("describe ", t, "");
    static char names[8][8]; SComponent& c = g_made[g_count]; sprintf(names[g_count], "new%d", g_count); c.table = g_view.table; c.name = names[g_count++]; c.destroyed = 0; return &c;
}
#pragma comment(linker, "/alternatename:?ConstructTradeDescription@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@JK_N0@Z=@Describe@24")
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(self >= &g_made[0] && self < &g_made[8] && flag == 1, "slot 0"); ++((SComponent*)self)->destroyed; return self; }
static void* __fastcall FindChild(void* self, int, const char* name)                              // takes the name by value: it destroys it
{
    --g_strings; Log(((SComponent*)self)->name, " finds ", name); if (self == &g_menu) return !strcmp(name, g_viewName) ? &g_view : 0;
    int i = (int)((SComponent*)self - g_items); if (i < 0 || i > 5) { Check(false, "FindChild of another component"); exit(1); } return i == 1 || i == 3 ? 0 : &g_old[i];
}
static void __fastcall SetDeletion(void* self, int, long method, SListNode* list) { Log(((SComponent*)self)->name, " goes", method == 1 ? "" : " (wrong method)"); Check(list->next == list, "the deletion"); free(list); --g_deletions; }
static void __fastcall AddPositionChild(void* self, int, void* child) { Log(((SComponent*)self)->name, " places ", ((SComponent*)child)->name); }
static void __fastcall SetName(void* self, int, const char* const* name) { Log(((SComponent*)self)->name, " is ", *name); }
static void __fastcall AddFakeChild(void* self, int, void* child) { Log(((SComponent*)self)->name, " shows ", ((SComponent*)child)->name); }
static void __fastcall AddChildDynamically(void* self, int, const SPointer* child)
{
    Log(((SComponent*)self)->name, " gets ", ((SComponent*)child->data)->name); Check(child->info != 0 && child->info->references == 1 && child->info->data == child->data && g_keptCount < 8, "the counted pointer");
    if (g_keep) { g_kept[g_keptCount] = *child; ++g_kept[g_keptCount++].info->references; }
}
static void MakeMap(char* at, SNode* n, int first, int size)                                      // header n[0]; the keys a, b, c (d, e, f) with b (e) as the root, or no node at all
{
    SMap* m = (SMap*)at; m->header = n; m->count = size; n[0].colour = 0; n[0].parent = 0; n[0].left = n[0].right = &n[0]; if (!size) return;
    for (int i = 1; i < 4; ++i) { n[i].left = n[i].right = 0; n[i].parent = &n[2]; n[i].colour = i == 2; n[i].key = &g_items[first + i - 1]; n[i].item = 100 * (first + i); n[i].count = 7; }
    n[2].parent = &n[0]; n[2].left = &n[1]; n[2].right = &n[3]; n[0].parent = &n[2]; n[0].left = &n[1]; n[0].right = &n[3];
}
static void Run(int buy, int sell, bool keep, const char* log)
{
    static SNode bought[4], sold[4]; static SComponent* components[2] = { &g_menu, &g_parent }; memset(&g_trade, 0x33, sizeof g_trade); g_log[0] = 0; g_news = g_count = g_keptCount = 0; g_keep = keep; int strings = g_strings;
    *(SComponent***)&g_trade.bytes[0xc] = components; *(SComponent***)&g_trade.bytes[0x10] = components + 2; MakeMap(&g_trade.bytes[0x144], bought, 0, buy); MakeMap(&g_trade.bytes[0x150], sold, 3, sell);
    reinterpret_cast<CTCInventoryTrade*>(&g_trade)->RefreshDescriptions();
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; return; }
    Check(g_strings == strings && g_news == g_count && g_keptCount == (keep ? g_count : 0), "the names and the blocks");
    for (int i = 0; i < g_count; ++i)
        if (keep) { Check(g_live[i] == 1 && g_kept[i].info->references == 1 && g_made[i].destroyed == 0, "the item holds the only reference"); --g_kept[i].info->references; g_kept[i].info->destroy(g_kept[i].data); Check(g_made[i].destroyed == 1, "the delete function"); operator delete(g_kept[i].info); }
        else Check(g_live[i] == 0 && g_made[i].destroyed == 1, "nobody keeps it: destroyed once, the count block freed once");
}
int main()
{
    static void *menu[160], *view[160], *parent[160], *item[160], *old[160]; int i; for (i = 0; i < 160; ++i) menu[i] = view[i] = parent[i] = item[i] = old[i] = (void*)OtherSlot;
    menu[0xc / 4] = (void*)FindChild; view[0] = (void*)Destroy; view[0x14c / 4] = (void*)SetName; view[0x238 / 4] = (void*)AddFakeChild; parent[0x1f0 / 4] = (void*)AddPositionChild;
    item[0xc / 4] = (void*)FindChild; item[0xf0 / 4] = (void*)AddChildDynamically; old[0xf8 / 4] = (void*)SetDeletion;
    g_menu.table = menu; g_view.table = view; g_parent.table = parent; for (i = 0; i < 6; ++i) { g_items[i].table = item; g_old[i].table = old; }
    Run(3, 3, true, "menu finds UI_SCROLLING_VIEWPORT_TEXT_AREA;a finds BUY NAME;old a goes;describe 100 1 1 0;new0 is BUY NAME;a gets new0;view shows new0;b finds BUY NAME;c finds BUY NAME;old c goes;describe 300 1 1 0;new1 is BUY NAME;c gets new1;view shows new1;d finds SELL NAME;e finds SELL NAME;old e goes;describe 500 1 0 0;new2 is SELL NAME;e gets new2;view shows new2;f finds SELL NAME;old f goes;describe 600 1 0 0;new3 is SELL NAME;f gets new3;view shows new3;");
    Run(3, 3, false, "menu finds UI_SCROLLING_VIEWPORT_TEXT_AREA;a finds BUY NAME;old a goes;describe 100 1 1 0;new0 is BUY NAME;a gets new0;view shows new0;b finds BUY NAME;c finds BUY NAME;old c goes;describe 300 1 1 0;new1 is BUY NAME;c gets new1;view shows new1;d finds SELL NAME;e finds SELL NAME;old e goes;describe 500 1 0 0;new2 is SELL NAME;e gets new2;view shows new2;f finds SELL NAME;old f goes;describe 600 1 0 0;new3 is SELL NAME;f gets new3;view shows new3;");
    Run(0, 3, true, "menu finds UI_SCROLLING_VIEWPORT_TEXT_AREA;d finds SELL NAME;e finds SELL NAME;old e goes;describe 500 1 0 0;new0 is SELL NAME;e gets new0;view shows new0;f finds SELL NAME;old f goes;describe 600 1 0 0;new1 is SELL NAME;f gets new1;view shows new1;");
    Run(3, 0, false, "menu finds UI_SCROLLING_VIEWPORT_TEXT_AREA;a finds BUY NAME;old a goes;describe 100 1 1 0;new0 is BUY NAME;a gets new0;view shows new0;b finds BUY NAME;c finds BUY NAME;old c goes;describe 300 1 1 0;new1 is BUY NAME;c gets new1;view shows new1;");
    Run(0, 0, true, "menu finds UI_SCROLLING_VIEWPORT_TEXT_AREA;");
    if (g_faults) return 1;
    printf("005ae6af_TEST PASS\n"); return 0;
}
