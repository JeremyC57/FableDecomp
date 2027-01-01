// Behaviour test for 0x00625ED0 CTCQuickAccessMenu::GlobalUpdate: links the row's object. A quitting menu deletes its parts, empties the list of selected lists, leaves mode 0x24, empties both icon maps, plays the exit sound and shows the ability buttons; an active one quits when a region loads (status not 0 and not 9) or the quest screen is active.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?GPreviousSelected@CList@NUISystem@@1V?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@A=_g_previous")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Manager@0")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Player@4")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@Players@4")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z=@RemoveMode@12")
#pragma comment(linker, "/alternatename:?SetSpecialAbilityButtonsAsDisplaying@CPlayerGui@@QAEX_N0@Z=@Buttons@16")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@Z=@EraseTree@12")
#pragma comment(linker, "/alternatename:@UpdateRow@12=?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Node { Node* next; Node* prev; void* data; }; struct Object { void** vft; };
static char g_log[300]; static Node* g_head; static Object g_manager; static char g_player, g_players; static Object g_part[3]; static void* g_parts[3];
static void Say(const char* what, long n) { sprintf(g_log + strlen(g_log), "%s%ld;", what, n); }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
static void __fastcall PartGone(Object* p, int, int flag) { WANT(flag == 1); Say("part", (long)(p - g_part)); }
static void __fastcall Observers(Object* m) { WANT(m == &g_manager); Say("observers", 0); }
static void __fastcall Params(Object* m) { WANT(m == &g_manager); Say("params", 0); }
static void __fastcall Child(Object* m) { WANT(m == &g_manager && g_head->next == g_head && g_head->prev == g_head); Say("child", 0); }
static void* g_managertable[64]; static void* g_parttable[2];
static Node* Fill() { static Node head; head.next = head.prev = &head; for (int i = 0; i < 3; ++i) { Node* n = (Node*)malloc(sizeof(Node)); n->next = head.next; n->prev = &head; head.next->prev = n; head.next = n; } return &head; }
static void Setup()
{
    int i; for (i = 0; i < 64; ++i) g_managertable[i] = (void*)NotASlot;
    g_managertable[6] = (void*)Observers; g_managertable[29] = (void*)Params; g_managertable[37] = (void*)Child; g_manager.vft = g_managertable; g_parttable[0] = (void*)PartGone;
    for (i = 0; i < 3; ++i) { g_part[i].vft = g_parttable; g_parts[i] = i == 1 ? 0 : &g_part[i]; }
}
extern "C" {
Node* g_previous;
Object* __fastcall Manager() { return &g_manager; }
struct Tree { Node* head; unsigned long count; long less; };
struct Entry { long type; void* data; }; struct Thing { char a[0x20]; unsigned long bits[9]; Entry* first; Entry* last; Entry* room; char less, dirty; };
struct Menu { void* vft; Thing* thing; long flags; bool active; char p0[3]; void** first; void** last; void** room; bool quitting; char p1[3]; };
static Menu g_menu; static Thing g_thing; static char g_world[0x200], g_main[0x30], g_guiobject; static unsigned char g_bag[0x220], g_quest[0x10]; static long g_def[0x200 / 4]; static long g_root[2];
void* g_component = g_main; void* g_gui[2] = { &g_guiobject, 0 };
void* __fastcall Players(Menu* m) { WANT(m == &g_menu && !m->active && !m->quitting); return &g_players; }
void* __fastcall Player(void* m) { WANT(m == &g_players); return &g_player; }
void __fastcall RemoveMode(void* p, int, long mode) { WANT(p == &g_player); Say("mode", mode); }
void __fastcall Buttons(void* g, int, bool a, bool b) { WANT(g == &g_guiobject); Say("buttons", a * 2 + b); }
void __fastcall EraseTree(Tree* t, int, void* root) { WANT(root == &g_root[(unsigned char*)t != g_bag + 0x1fc]); Say("erase", (long)((unsigned char*)t - g_bag)); }
void __fastcall UpdateRow(Menu* self, int, bool paused);
}
static void** __fastcall MiscDef(Object* m, int, void** out) { WANT(m == &g_manager); ++g_def[1]; *out = g_def; return out; }
static void __fastcall Sound(Object* m, int, void* name, long times) { WANT(m == &g_manager && name == (char*)g_def + 0x1a8 && times == 1 && g_def[1] == 2); Say("sound", 0); }
static void __fastcall DefGone(void* d) { WANT(d == g_def); Say("gone", 0); }
static void Load(long status) { *(long*)(g_world + 0x104) = status; }
static const char* Run() { g_log[0] = 0; UpdateRow(&g_menu, 0, false); return g_log; }
static bool Quits(long status, bool known, bool quest) { Load(status); g_quest[0xc] = quest; if (known) g_thing.bits[7] |= 1u << 28; else g_thing.bits[7] = 0; g_menu.active = true; g_menu.quitting = false; WANT(Run()[0] == 0 && g_menu.active); return g_menu.quitting; }
int main()
{
    Setup(); static void* deftable[2] = { (void*)NotASlot, (void*)DefGone }; g_def[0] = (long)deftable; g_managertable[42] = (void*)MiscDef; g_managertable[40] = (void*)Sound;
    *(void**)(g_main + 0x24) = g_world; static Entry tc[2] = { { 0x11, g_bag }, { 0xfc, g_quest } }; g_thing.first = tc; g_thing.last = g_thing.room = tc + 2; g_thing.bits[0] = 1u << 17; g_menu.thing = &g_thing;
    Tree* items = (Tree*)(g_bag + 0x1fc); Tree* icons = (Tree*)(g_bag + 0x208); static struct Top { Node* a; Node* prev; void* left; void* right; } top[2];
    for (int round = 0; round < 2; ++round) {
        g_head = g_previous = Fill(); g_menu.first = g_parts; g_menu.last = g_menu.room = g_parts + 3; g_menu.active = g_menu.quitting = true; g_def[1] = 1;
        items->head = (Node*)&top[0]; icons->head = (Node*)&top[1]; items->count = 3; icons->count = round ? 0 : 2; top[0].prev = (Node*)&g_root[0]; top[1].prev = (Node*)&g_root[1];
        WANT(strcmp(Run(), round ? "part0;part2;observers0;params0;child0;mode36;erase508;sound0;buttons1;" : "part0;part2;observers0;params0;child0;mode36;erase508;erase520;sound0;buttons1;") == 0);
        WANT(g_menu.first == g_parts && g_menu.last == g_parts && g_def[1] == 1 && items->count == 0 && icons->count == 0 && top[0].prev == 0 && (round || top[1].prev == 0) && top[0].left == &top[0] && top[0].right == &top[0]);
    }
    WANT(!Quits(0, true, false)); WANT(!Quits(9, true, false)); WANT(Quits(1, true, false)); WANT(Quits(8, true, false)); WANT(Quits(10, true, false)); WANT(Quits(0, true, true)); WANT(Quits(9, true, true));
    g_menu.active = false; g_menu.quitting = false; Load(1); g_quest[0xc] = 1; WANT(Run()[0] == 0 && !g_menu.quitting);
    printf(g_bad ? "00625ed0_TEST FAIL\n" : "00625ed0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
