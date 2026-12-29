// Behaviour test for CTCQuickAccessMenu::GetItemsListUI 0x006276F0, linked with the row's object (which holds ConstructItemCategoryList too, so the menu entries are made for real). The items
// of the hero, without the expressions, go into five categories (an unknown one is "others") and are counted. If there is any, a list with five places gets one entry for each category
// in a fixed order with the text of its symbol, gifts being checked for a target; the list is returned. Without items there is no list and the number is 0.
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
static bool g_nothing; static SInfo g_witness = { 1000, 0, 0 }; static void** g_dirty;              // g_nothing: the manager makes no component
static void DirtyStack() { void* a[512]; for (int i = 0; i < 512; ++i) a[i] = &g_witness; g_dirty = a; }                  // a counted pointer of the row that does not become empty would let go of this one
static void** g_tables[4];                                                                        // menu entry, list, list of actions, all others
static SComponent* Make(const char* name, void** table) { if (g_count == 24) { Check(false, "too many components"); exit(1); } SComponent& c = g_made[g_count++]; c.table = table; c.name = name; c.destroyed = 0; return &c; }
extern "C" void* __fastcall MenuEntry(void* self, int, const void* title, float a, float b, const char* const* name, float c, const char* text, float d, const char* button)
{
    char t[160]; Check(self == g_manager && a == 0.0f && b == 1.0f && c == 0.0f && d == 0.0f && !*text && !strcmp(button, "PC_BUTTON_BASTARD"), "CreateMenuEntryComponent"); Gone(&text); Gone(&button);       // the two strings by value
    Check(!strcmp(*name, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS"), "the template of the menu entry"); sprintf(t, "entry [%.60s]", Text(title)); Log(t); return Make("entry", g_tables[0]);
}
extern "C" void* __fastcall Create(void* self, int, const char* const* name, unsigned char flag)
{
    Check(self == g_manager && flag == 0, "CreateComponent"); char t[100]; sprintf(t, "new %.80s", *name); Log(t); if (g_nothing) return 0; if (!strcmp(*name, "UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS")) return Make("list", g_tables[1]);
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
static struct { long fill[5]; void* bank; } g_game; static long g_bank[4]; extern "C" { void* g_mainGame = &g_game; } static const SPair* g_items; static int g_itemCount;
extern "C" void* __fastcall GetText(void* self, int, void* result, const char* const* symbol) { char t[60]; Check(self == g_bank, "GetTextBySymbol"); sprintf(t, "%.50s", *symbol); Log(t); WideMake(result); strcpy(Text(result), *symbol + 14); return result; }
extern "C" void* __fastcall WideAssign(void* self, int, const void* other) { strcpy(Text(self), Text(other)); return self; }
extern "C" bool __fastcall IsExpression(long item) { return item >= 900; }
extern "C" long __fastcall Category(long item) { Check(item < 900, "the category of an expression"); return item / 100; }
extern "C" void __fastcall AllItems(void* self, int, SItems* result)
{
    Check(self == g_inventory && result->start == 0 && result->finish == 0 && result->end == 0, "GetAllItems"); if (!g_itemCount) return; result->start = (SPair*)malloc((g_itemCount + 2) * sizeof(SPair)); memcpy(result->start, g_items, g_itemCount * sizeof(SPair)); result->finish = result->start + g_itemCount; result->end = result->finish + 2;
    for (int i = 0; i < 2; ++i) { result->finish[i].first = 777; result->finish[i].second = 1000; }                       // room behind the items that the row must not read
}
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
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetText@16")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@WideAssign@12")
#pragma comment(linker, "/alternatename:?IsExpression@CTCInventoryItem@@SI_NJ@Z=@IsExpression@4")
#pragma comment(linker, "/alternatename:?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z=@Category@4")
#pragma comment(linker, "/alternatename:?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z=@AllItems@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_mainGame")
extern "C" void* __fastcall ItemsList(void* self, int, long* number, void* top);
#pragma comment(linker, "/alternatename:@ItemsList@16=?GetItemsListUI@CTCQuickAccessMenu@@AAEPAVCComponent@NUISystem@@AAJPAV23@@Z")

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
static void Run(const SPair* items, int count, int target, bool keep, long number, bool list, const char* log)
{
    Prepare(keep, true, target); g_game.bank = g_bank; g_items = items; g_itemCount = count; long n = 0x5555; DirtyStack(); void* made = ItemsList(&g_menu, 0, &n, &g_top);
    Compare(log); Check(g_witness.references == 1000, "a pointer without a component is empty"); Check(n == number && WideAlive() == 0 && made == (list ? (void*)&g_made[1] : (void*)0), "the number of items, the texts and the list that is returned"); if (!g_faults) LetGo(list ? 1 : -1);
}
int main()
{
#define FIRST "new UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS;"
#define LIST "new UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS;list offsets 5;"
#define NONE(symbol) "TEXT_GUI_MENU_" symbol ";entry [" symbol "];list scrolls entry;entry finds UI_SELECTION_ARROW_RIGHT;right goes;entry unavailable;"
#define SOME(symbol, number, kinds, target, items) "TEXT_GUI_MENU_" symbol ";entry [" symbol " x" number "];list scrolls entry;new UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS;entry gets list;list offsets " kinds ";" target "new UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS;actions default 0;items " items ";list actions;"
    static const SPair all[10] = { { 401, 1 }, { 5, 2 }, { 101, 3 }, { 900, 1000 }, { 202, 4 }, { 102, 5 }, { 303, 6 }, { 700, 7 }, { 101, 8 }, { 201, 9 } }; static const SPair expressions[2] = { { 901, 1 }, { 950, 2 } }; static const SPair gift[1] = { { 250, 12 } }; static const SPair unknown[6] = { { 701, 1 }, { 702, 2 }, { 703, 3 }, { 704, 4 }, { 705, 5 }, { 706, 6 } };
    Run(all, 10, 2, true, 45, true, FIRST LIST SOME("TROPHIES", "2", "1", "", "5=2") SOME("POTIONS", "16", "2", "", "101=11 102=5") SOME("GIFTS", "13", "2", "target;", "201=9 202=4") SOME("PRODUCE", "6", "1", "", "303=6") SOME("OTHERS", "8", "2", "", "401=1 700=7"));
    Run(0, 0, 2, false, 0, false, FIRST); Run(expressions, 2, 2, true, 0, false, FIRST);
    Run(gift, 1, 2, false, 12, true, FIRST LIST NONE("TROPHIES") NONE("POTIONS") SOME("GIFTS", "12", "1", "target;", "250=12") NONE("PRODUCE") NONE("OTHERS"));
    Run(all, 1, 2, false, 1, true, FIRST LIST NONE("TROPHIES") NONE("POTIONS") NONE("GIFTS") NONE("PRODUCE") SOME("OTHERS", "1", "1", "", "401=1")); Run(all + 1, 1, 2, false, 2, true, FIRST LIST SOME("TROPHIES", "2", "1", "", "5=2") NONE("POTIONS") NONE("GIFTS") NONE("PRODUCE") NONE("OTHERS"));
    Run(all + 2, 1, 2, false, 3, true, FIRST LIST NONE("TROPHIES") SOME("POTIONS", "3", "1", "", "101=3") NONE("GIFTS") NONE("PRODUCE") NONE("OTHERS")); Run(all + 6, 1, 2, false, 6, true, FIRST LIST NONE("TROPHIES") NONE("POTIONS") NONE("GIFTS") SOME("PRODUCE", "6", "1", "", "303=6") NONE("OTHERS"));
    // six items of an unknown category: the vector grows with the first, second, third and fifth, the others go into the room that is there
    Run(unknown, 6, 2, false, 21, true, FIRST LIST NONE("TROPHIES") NONE("POTIONS") NONE("GIFTS") NONE("PRODUCE") SOME("OTHERS", "21", "6", "", "701=1 702=2 703=3 704=4 705=5 706=6"));
    g_nothing = true; Run(0, 0, 2, false, 0, false, FIRST); g_nothing = false;
    if (g_faults) return 1;
    printf("006276f0_TEST PASS\n"); return 0;
}
