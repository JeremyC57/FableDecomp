// Behaviour test for 0x005CD074: CTCInventoryStats::ConstructScreen(NUISystem::CComponent* topLevel)
// It links the row's own object. Expected from the code of Fable.exe: the screen UI_STATS_LIST is made and returned; one action of type 3 leads to the top-level menu with state 0, and, when that menu is there, a second one with state 1; the experience entry gets the first as its selected action (twice when both entries are there), both entries get the second as their back action; both actions are given up at the end.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#include <stdlib.h>
static void Log(const char* what, const char* more) { strcat(g_log, what); strcat(g_log, more); strcat(g_log, " "); }
static void* g_table[94]; static void** g_screen; static void** g_topLevel; static struct Component { void** Table; char Base[0x14]; void* Param[2]; } g_menu, g_personality, g_experience;
static char g_manager[4]; static bool g_first, g_second, g_hasPersonality, g_hasExperience, g_noState; static int g_menus, g_texts, g_releases;
struct Action { long Type; long** List; void* Things; long Valid; }; static Action* g_action[2]; static int g_actions;     // 16 bytes; List: the header node, next and previous first
static const char* Name(void* p) { return p == &g_menu ? "menu" : p == &g_personality ? "personality" : p == &g_experience ? "experience" : p == &g_screen ? "screen" : p == &g_topLevel ? "top" : "other"; }
static const char* Which(void* a) { return a == g_action[0] ? "first" : a == g_action[1] ? "second" : "other"; }
static void* g_blocks[32]; static int g_blockCount, g_news;                                // three blocks for each action: the action, its count block, the state parameter
void* __cdecl operator new(size_t size) { int turn = g_news++ % 3; CHECK(size == (turn ? 12u : 16u)); if (turn == 2 && g_noState) return 0; void* p = malloc(size); memset(p, 0xAB, size); g_blocks[g_blockCount++] = p; return p; }
void __cdecl operator delete(void*) { CHECK(false); }
extern "C" void* __fastcall Instance() { return g_manager; }
extern "C" const char** __fastcall MakeText(const char** p, void*, const char* text, long length) { CHECK(length == -1); ++g_texts; *p = text; return p; }
extern "C" void __fastcall DestroyText(const char** p) { CHECK(!strcmp(*p, "UI_STATS_LIST")); --g_texts; }
extern "C" void* __fastcall Create(void* p, void*, const char** name, int flag) { CHECK(p == g_manager && !(flag & 0xFF)); Log("create:", *name); return &g_screen; }
extern "C" Action* __fastcall MakeAction(Action* a) { long** n = (long**)malloc(12); n[0] = n[1] = (long*)n; a->Type = 77; a->List = n; a->Things = 0; a->Valid = 1; CHECK(g_actions < 2); g_action[g_actions++] = a; return a; }
static void* __fastcall FindChild(void* p, void*, const char* name)
{
    --g_texts; Log(Name(p), ""); Log("find:", name);
    if (p == &g_topLevel) { CHECK(!strcmp(name, "UI_TOP_LEVEL_MENU_SCREEN")); return (g_menus++ ? g_second : g_first) ? &g_menu : 0; }
    CHECK(p == &g_screen);
    if (!strcmp(name, "UI_MENU_ENTRY_PERSONALITY")) return g_hasPersonality ? &g_personality : 0;
    if (!strcmp(name, "UI_MENU_ENTRY_EXPERIENCE")) return g_hasExperience ? &g_experience : 0;
    CHECK(!strcmp(name, "UI_STATS_EXP_SCREEN")); return 0;
}
static void __fastcall WrongSlot(void*) { CHECK(false); }
static void __fastcall Selected(void* p, void*, void** action) { Log(Name(p), ""); Log("selected:", Which(*action)); }
static void __fastcall Back(void* p, void*, void** action) { Log(Name(p), ""); Log("back:", Which(*action)); }
// the parameters of an action as they are when it is given up: the menu, then a state parameter (kind 2 at +4, the state at +8)
extern "C" void __fastcall Release(void** pointer)
{
    int i = pointer[0] == g_action[1]; Action* a = (Action*)pointer[0]; Log("release:", Which(a)); ++g_releases; long* count = (long*)pointer[1]; CHECK(count && count[0] == 1 && (void*)count[2] == a && a->Type == 3);
    long** head = (long**)a->List; long** one = (long**)head[0]; CHECK(one != head); long** two = (long**)one[0]; CHECK(two != head && (long**)two[0] == head && (long**)head[1] == two && (long**)two[1] == one && (long**)one[1] == head);
    CHECK((void*)one[2] == ((i ? true : g_first) ? (void*)g_menu.Param : 0)); long* state = (long*)two[2];
    if (g_noState) CHECK(state == 0); else CHECK(state[1] == 2 && state[2] == i);
}
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyText@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
#pragma comment(linker, "/alternatename:??0CAction@NUISystem@@QAE@XZ=@MakeAction@4")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXXZ=@Release@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCActionParam@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCActionParamState@NUISystem@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CAction@NUISystem@@QAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* stats, void*, void* topLevel);
#pragma comment(linker, "/alternatename:@Function@12=?ConstructScreen@CTCInventoryStats@@UAEPAVCComponent@NUISystem@@PAV23@@Z")
int main()
{
    int i; for (i = 0; i < 94; ++i) g_table[i] = (void*)WrongSlot; g_table[3] = (void*)FindChild; g_table[66] = (void*)Selected; g_table[68] = (void*)Back;
    g_screen = g_topLevel = g_menu.Table = g_personality.Table = g_experience.Table = g_table; char stats[16];
    for (int entries = 0; entries < 3; ++entries) for (int menus = 0; menus < 4; ++menus) for (int none = 0; none < 2; ++none) {
        g_hasPersonality = entries == 2; g_hasExperience = entries != 0; g_first = (menus & 1) != 0; g_second = (menus & 2) != 0; g_noState = none != 0;
        g_menus = g_actions = g_texts = g_releases = g_news = 0; g_action[0] = g_action[1] = 0;
        CHECK(Function(stats, 0, &g_topLevel) == &g_screen); char want[1024];
        strcpy(want, "create:UI_STATS_LIST screen find:UI_MENU_ENTRY_EXPERIENCE screen find:UI_MENU_ENTRY_PERSONALITY screen find:UI_STATS_EXP_SCREEN top find:UI_TOP_LEVEL_MENU_SCREEN top find:UI_TOP_LEVEL_MENU_SCREEN ");
        if (g_second) {
            strcat(want, "screen find:UI_MENU_ENTRY_PERSONALITY screen find:UI_MENU_ENTRY_EXPERIENCE ");
            if (g_hasPersonality) strcat(want, "personality back:second experience selected:first ");
            if (g_hasExperience) strcat(want, "experience back:second experience selected:first ");
            strcat(want, "release:second ");
        }
        strcat(want, "release:first "); EXPECT(want); CHECK(g_texts == 0 && g_menus == 2 && g_releases == (g_second ? 2 : 1) && g_actions == g_releases);
        while (g_blockCount) free(g_blocks[--g_blockCount]);
    }
    printf(g_fails ? "005cd074_TEST FAIL\n" : "005cd074_TEST PASS\n");
    return g_fails ? 1 : 0;
}
