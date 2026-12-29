// Behaviour test for CTCQuickAccessMenu::ConstructItemCategoryList 0x00626E40, linked with the row's object. The menu entry has the name of the category and, if there are items, " x" and
// their number; it goes into the list. Without items it loses its arrow and is unavailable. With items their numbers are added up by item in a map, the entry gets a list with one
// place for every kind of item, and the item lists are made with a list of actions: the one for things that cannot be used if these are gifts and the target is no living thing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SListNode { SListNode* next; SListNode* previous; void* value; };
struct SPair { long first, second; };                                                             // an item and its number
struct SItems { SPair* start; SPair* finish; SPair* end; };                                       // vector<pair<long, long> >
struct SNode { long colour; SNode* parent; SNode* left; SNode* right; SPair value; };             // node of map<long, long>
struct SMap { SNode* header; unsigned long count; char compare; };
struct SEntry { long type; void* component; };                                                    // pair<ETCInterfaceType, CTCBase*>
struct SComponent { void** table; const char* name; int destroyed; };
static union { char bytes[0xa0]; unsigned long words[0x28]; } g_thing, g_target; static struct { void* table; void* thing; long fill[0x20]; } g_menu; static struct { void** table; } g_targeting; static long g_inventory[0x20], g_other[4], g_manager[4];
static int g_faults, g_strings, g_deletions; static char g_log[8192]; static bool g_keep, g_arrows; static SComponent g_top = { 0, "top", 0 }, g_plist = { 0, "plist", 0 }, g_right = { 0, "right", 0 }, g_unusable = { 0, "unusable", 0 }, g_arrow = { 0, "arrow", 0 };
static SComponent g_made[24]; static int g_count; static SPointer g_kept[40]; static int g_keptCount; static char g_pool[24][16]; static int g_live[24], g_news; static void* g_targeted;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static void Log(const char* text) { if (strlen(g_log) + strlen(text) + 2 < sizeof g_log) { strcat(g_log, text); strcat(g_log, ";"); } else { Check(false, "the log is full"); exit(1); } }
static void Log(const void* of, const char* text) { char t[200]; sprintf(t, "%.60s %.120s", ((const SComponent*)of)->name, text); Log(t); }
void* __cdecl operator new(size_t size) { if (g_news == 24 || size != 12) { Check(false, "operator new"); exit(1); } g_live[g_news] = 1; memset(g_pool[g_news], 0x5a, 16); return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0;
}
extern "C" void* __fastcall Instance() { return g_manager; }
static const void* g_names[16];                                                                   // where the names that are alive stand
static void Gone(const void* name) { int i = 0; while (i < g_strings && g_names[i] != name) ++i; Check(i < g_strings, "a name that is not alive is destroyed"); if (i < g_strings) g_names[i] = g_names[--g_strings]; }
extern "C" void* __fastcall StringMake(void* self, int, const char* text, long length) { Check(length == -1, "the length of a name"); *(const char**)self = text; Check(g_strings < 16, "too many names"); if (g_strings < 16) g_names[g_strings++] = self; return self; }
extern "C" void __fastcall StringDrop(void* self) { Gone(self); }
// a wide string is the number of a text here
static char g_text[32][64]; static int g_used[32];
static char* Text(const void* self) { long n = *(const long*)self; if (n < 0 || n > 31 || !g_used[n]) { Check(false, "a wide string that is not alive"); exit(1); } return g_text[n]; }
extern "C" void* __fastcall WideMake(void* self) { int n = 0; while (n < 31 && g_used[n]) ++n; Check(!g_used[n], "too many wide strings"); g_used[n] = 1; g_text[n][0] = 0; *(long*)self = n; return self; }
extern "C" void* __fastcall WideCopy(void* self, int, const void* other) { const char* t = Text(other); WideMake(self); strcpy(Text(self), t); return self; }
extern "C" void __fastcall WideDrop(void* self) { Text(self); g_used[*(long*)self] = 0; *(long*)self = -1; }
extern "C" void* __fastcall WideAdd(void* self, int, const void* other) { strcat(Text(self), Text(other)); return self; }
extern "C" void __cdecl WideFormat(void* self, const wchar_t* format, ...) { va_list a; va_start(a, format); Check(format[0] == '%' && format[1] == 'd' && !format[2], "Sprintf"); sprintf(Text(self), "%d", va_arg(a, int)); va_end(a); }
extern "C" void* __fastcall XString(void* result) { WideMake(result); strcpy(Text(result), " x"); return result; }
static int WideAlive() { int c = 0; for (int i = 0; i < 32; ++i) c += g_used[i]; return c; }
static void** g_tables[4];                                                                        // menu entry, list, list of actions, all others
static SComponent* Make(const char* name, void** table) { if (g_count == 24) { Check(false, "too many components"); exit(1); } SComponent& c = g_made[g_count++]; c.table = table; c.name = name; c.destroyed = 0; return &c; }
extern "C" void* __fastcall MenuEntry(void* self, int, const void* title, float a, float b, const char* const* name, float c, const char* text, float d, const char* button)
{
    char t[160]; Check(self == g_manager && a == 0.0f && b == 1.0f && c == 0.0f && d == 0.0f && !*text && !strcmp(button, "PC_BUTTON_BASTARD"), "CreateMenuEntryComponent"); Gone(&text); Gone(&button);       // the two strings by value
    Check(!strcmp(*name, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS"), "the template of the menu entry"); sprintf(t, "entry [%.60s]", Text(title)); Log(t); return Make("entry", g_tables[0]);
}
extern "C" void* __fastcall Create(void* self, int, const char* const* name, unsigned char flag)
{
    Check(self == g_manager && flag == 0, "CreateComponent"); char t[100]; sprintf(t, "new %.80s", *name); Log(t); if (!strcmp(*name, "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS")) return Make("list", g_tables[1]);
    Check(!strcmp(*name, "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS") || !strcmp(*name, "UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS_CANT_USE"), "the name of a component"); return Make("actions", g_tables[2]);
}
extern "C" void* __fastcall InsertUnique(SMap* self, int, void** result, const SPair* value)       // map<long, long>::insert_unique without the balance; the nodes are malloc's, as the row frees them so
{
    SNode* h = self->header; SNode* at = h; SNode* n = h->parent; bool left = true; while (n) { at = n; if (value->first == n->value.first) { Check(false, "a key is inserted twice"); exit(1); } left = value->first < n->value.first; n = left ? n->left : n->right; }
    SNode* made = (SNode*)malloc(sizeof(SNode)); made->colour = 0; made->parent = at; made->left = made->right = 0; made->value = *value; ++self->count;
    if (at == h) h->parent = h->left = h->right = made; else if (left) { at->left = made; if (h->left == at) h->left = made; } else { at->right = made; if (h->right == at) h->right = made; }
    result[0] = made; *(bool*)&result[1] = true; return result;
}
static void Walk(const SNode* n, char* t) { if (!n) return; Walk(n->left, t); sprintf(t + strlen(t), " %ld=%ld", n->value.first, n->value.second); Walk(n->right, t); }
static void Keep(const SPointer* p) { Check(p->info != 0 && p->info->references >= 1 && p->info->data == p->data && g_keptCount < 40, "the counted pointer"); if (g_keep) { g_kept[g_keptCount] = *p; ++g_kept[g_keptCount++].info->references; } }
extern "C" void __fastcall ItemLists(void* self, int, const SMap* map, const SComponent* list, const void* top, const SPointer* actions)
{
    char t[200] = "items"; Check(self == &g_menu && top == &g_top, "ContructItemLists"); Walk(map->header->parent, t); Log(t); Log(list, ((SComponent*)actions->data)->name); Keep(actions);
}
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(self >= &g_made[0] && self < &g_made[24] && flag == 1, "slot 0"); ++((SComponent*)self)->destroyed; return self; }
static void __fastcall AddScrolling(void* self, int, const SPointer* child) { char t[40]; sprintf(t, "scrolls %s", ((SComponent*)child->data)->name); Log(self, t); Keep(child); }
static void __fastcall AddChild(void* self, int, const SPointer* child) { char t[40]; sprintf(t, "gets %s", ((SComponent*)child->data)->name); Log(self, t); Keep(child); }
static void __fastcall InitialiseOffsets(void* self, int, unsigned long number) { char t[40]; sprintf(t, "offsets %lu", number); Log(self, t); }
static void __fastcall SetDefaultChild(void* self, int, long child) { char t[40]; sprintf(t, "default %ld", child); Log(self, t); }
static void __fastcall MakeUnavailable(void* self) { Log(self, "unavailable"); }
static void* __fastcall FindChild(void* self, int, const char* name)                              // takes the name by value: it destroys it
{
    Gone(&name); char t[100]; sprintf(t, "finds %.80s", name); Log(self, t); const char* own = ((SComponent*)self)->name;
    if (!strcmp(own, "entry") && !strcmp(name, "UI_SELECTION_ARROW_RIGHT")) return g_arrows ? &g_right : 0; if (!strcmp(own, "actions") && !strcmp(name, "UI_MENU_ENTRY_QUICK_ACCESS_ITEM_ACTION_NOT_USE")) return &g_unusable;
    if (self == &g_unusable && !strcmp(name, "UI_SELECTION_ARROW_RIGHT_FOR_QUICK_ACCESS")) return g_arrows ? &g_arrow : 0; Check(false, "FindChild"); return 0;
}
static void __fastcall SetDeletion(void* self, int, long method, SListNode* list) { Log(self, method == 1 ? "goes" : "goes (wrong method)"); Check(list->next == list && list->previous == list, "the deletion"); free(list); }
static void* __fastcall GetTargeted(void* self) { Check(self == &g_targeting, "GetPTargetedThing"); Log("target"); return g_targeted; }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDrop@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@WideMake@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@WideCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideDrop@4")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@WideAdd@12")
#pragma comment(linker, "/alternatename:?Sprintf@CWideString@@QAAXPBGZZ=_WideFormat")
#pragma comment(linker, "/alternatename:?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ=@XString@4")
#pragma comment(linker, "/alternatename:?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z=@MenuEntry@40")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@_N@2@ABU?$pair@$$CBJJ@2@@Z=@InsertUnique@16")
#pragma comment(linker, "/alternatename:?ContructItemLists@CTCQuickAccessMenu@@AAEXAAV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@PAVCList@NUISystem@@PAVCComponent@5@AAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=@ItemLists@24")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@NotHere@0")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@NotHere@0")
#pragma comment(linker, "/alternatename:?IsExpression@CTCInventoryItem@@SI_NJ@Z=@NotHere@0")
#pragma comment(linker, "/alternatename:?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z=@NotHere@0")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@NotHere@0")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=@NotHere@0")
extern "C" void __fastcall NotHere() { OtherSlot(0); }                                             // callees of the other function of the file, 0x006276F0
extern "C" void __fastcall MakeCategory(void* self, int, void* name, void* list, const SItems* items, void* top, unsigned long gifts);
#pragma comment(linker, "/alternatename:@MakeCategory@28=?ConstructItemCategoryList@CTCQuickAccessMenu@@AAEXAAVCWideString@@PAVCList@NUISystem@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCComponent@4@_N@Z")

static void Prepare(bool keep, bool arrows, int target)                                           // target: 0 no thing, 1 a dead one, 2 one that lives, -1 the parent has no targeting
{
    static void *entry[180], *list[180], *actions[180], *other[180], *targeting[40]; int i; for (i = 0; i < 180; ++i) entry[i] = list[i] = actions[i] = other[i] = (void*)OtherSlot; for (i = 0; i < 40; ++i) targeting[i] = (void*)OtherSlot;
    entry[0] = list[0] = actions[0] = (void*)Destroy; entry[0xc / 4] = actions[0xc / 4] = other[0xc / 4] = (void*)FindChild; entry[0xec / 4] = (void*)AddChild; entry[0x170 / 4] = other[0x170 / 4] = (void*)MakeUnavailable; other[0xf8 / 4] = (void*)SetDeletion;
    list[0x260 / 4] = (void*)AddScrolling; list[0x270 / 4] = (void*)InitialiseOffsets; actions[0x278 / 4] = (void*)SetDefaultChild; targeting[0x84 / 4] = (void*)GetTargeted;
    g_tables[0] = entry; g_tables[1] = list; g_tables[2] = actions; g_tables[3] = other; g_top.table = g_right.table = g_unusable.table = g_arrow.table = other; g_plist.table = list; g_targeting.table = targeting;
    static SEntry e[5] = { { 7, g_other }, { 8, &g_targeting }, { 9, g_other }, { 0x11, g_inventory }, { 0x12, g_other } }; memset(&g_thing, 0, sizeof g_thing); for (i = 0; i < 5; ++i) g_thing.words[8 + e[i].type / 32] |= 1UL << e[i].type % 32;
    if (target < 0) g_thing.words[8] &= ~(1UL << 8); *(SEntry**)&g_thing.bytes[0x44] = e; *(SEntry**)&g_thing.bytes[0x48] = e + 5; *(SEntry**)&g_thing.bytes[0x4c] = e + 5; g_menu.thing = &g_thing;
    memset(&g_target, 0xfe, sizeof g_target); g_target.bytes[0x91] = target == 1 ? (char)0xff : (char)0xfe; g_targeted = target > 0 ? &g_target : 0; g_log[0] = 0; g_news = g_count = g_keptCount = 0; g_keep = keep; g_arrows = arrows;
}
static void Compare(const char* log)
{
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; }
}
static void LetGo(int loose)                                                                      // loose: this component went out by address, without a counted pointer
{
    int i, held[24] = { 0 }; for (i = 0; i < g_keptCount; ++i) ++held[(SComponent*)g_kept[i].data - g_made]; Check(g_strings == 0 && g_news == g_count - (loose >= 0 ? 1 : 0), "the names and the blocks"); if (g_faults) return;
    for (i = 0; i < g_count; ++i) Check(g_made[i].destroyed == (held[i] || i == loose ? 0 : 1), "a component that nobody keeps is destroyed once");
    for (i = 0; i < g_keptCount; ++i) { SInfo* n = g_kept[i].info; Check(n->references == held[(SComponent*)n->data - g_made], "only the others still hold it"); --held[(SComponent*)n->data - g_made]; if (--n->references == 0) { n->destroy(n->data); Check(((SComponent*)n->data)->destroyed == 1, "the delete function"); operator delete(n); } }
    for (i = 0; i < g_news; ++i) Check(g_live[i] == 0, "the count blocks");
}
static void Run(int kinds, bool gifts, int target, bool arrows, bool keep, const char* log)     // kinds -1: no item, but a block for some
{
    static SPair pairs[5] = { { 5, 2 }, { 3, 1 }, { 5, 4 }, { 9, 30 }, { 3, 100 } }; SItems items = { pairs, pairs + (kinds < 0 ? 0 : kinds), pairs + 5 }; if (!kinds) items.start = items.finish = items.end = 0; SPair was[5]; memcpy(was, pairs, sizeof was);
    Prepare(keep, arrows, target); long name; WideMake(&name); strcpy(Text(&name), "Gifts"); MakeCategory(&g_menu, 0, &name, &g_plist, &items, &g_top, 0xcccccc00UL | (gifts ? 1 : 0));
    Compare(log); Check(!strcmp(Text(&name), "Gifts") && WideAlive() == 1 && !memcmp(was, pairs, sizeof was), "the name and the items stay, no text is left over"); WideDrop(&name); if (!g_faults) LetGo(-1);
}
int main()
{
#define USABLE "new UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS;actions default 0;"
#define UNUSABLE "new UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS_CANT_USE;actions default 0;actions finds UI_MENU_ENTRY_QUICK_ACCESS_ITEM_ACTION_NOT_USE;unusable finds UI_SELECTION_ARROW_RIGHT_FOR_QUICK_ACCESS;"
#define LIST(places) "plist scrolls entry;new UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS;entry gets list;list offsets " places ";"
    Run(0, false, 2, true, true, "entry [Gifts];plist scrolls entry;entry finds UI_SELECTION_ARROW_RIGHT;right goes;entry unavailable;"); Run(0, true, 0, false, false, "entry [Gifts];plist scrolls entry;entry finds UI_SELECTION_ARROW_RIGHT;entry unavailable;");
    Run(5, false, 0, true, true, "entry [Gifts x137];" LIST("3") USABLE "items 3=101 5=6 9=30;list actions;"); Run(1, true, 2, true, false, "entry [Gifts x2];" LIST("1") "target;" USABLE "items 5=2;list actions;");
    Run(3, true, 0, true, true, "entry [Gifts x7];" LIST("2") "target;" UNUSABLE "arrow goes;unusable unavailable;items 3=1 5=6;list actions;"); Run(4, true, 1, false, false, "entry [Gifts x37];" LIST("3") "target;" UNUSABLE "unusable unavailable;items 3=1 5=6 9=30;list actions;");
    Run(-1, false, 0, false, true, "entry [Gifts];plist scrolls entry;entry finds UI_SELECTION_ARROW_RIGHT;entry unavailable;");
    Run(2, true, -1, true, true, "entry [Gifts x3];" LIST("2") USABLE "items 3=1 5=2;list actions;");
    if (g_faults) return 1;
    printf("00626e40_TEST PASS\n"); return 0;
}
