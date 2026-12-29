// Behaviour test for 0x005F6BD6: CTCInventoryAbilities::SetAbilityAsAvailable(EHeroAbility, bool, bool)
// linked with the row's own object: the level, the order of receipt, the free button, the tutorial flag and the assigned row.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SEntry { long Button; long Ability; };
struct SMap { SEntry* First; SEntry* Last; SEntry* Capacity; char Compare; char Dirty; char Pad[2]; };                                          // CVectorMap<long, EHeroAbility>
static SEntry g_entries[10];
static void Note(const char* f, long a, long b, long c) { char line[128]; sprintf(line, f, a, b, c); Log(line); }

struct SOrder { long* First; long* Last; long* Capacity; };
struct SAbilities { char Head[0x140]; char Tutorial; char Initialised; char Pad1[2]; long Row; char Pad2[0xC]; SOrder Received; SEntry* Levels; char Pad3[8]; SMap Buttons; char Tail[16]; };
static SAbilities g_self; static long g_order[10]; static long g_behind; /* what stands behind the end of the order: never looked at */ static long g_assignable, g_buttons; static SEntry g_levels[30];
static char g_playerManager, g_interface; static struct { char Head[12]; void* Interface; } g_player = { { 0 }, &g_interface };
extern "C" void* __fastcall PeekManager(void* self) { CHECK(self == &g_self); return &g_playerManager; }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_playerManager); return &g_player; }
extern "C" long __fastcall NumberOfButtons(void* self) { CHECK(self == &g_interface); return g_buttons; }
extern "C" long __fastcall NumAssignable(void* self) { CHECK(self == &g_self); return g_assignable; }
extern "C" void __fastcall SetToButton(void* self, int, long ability, long button, unsigned long flag) { CHECK(self == &g_self); Note("button%ld:%ld,%ld", button, ability, (unsigned char)flag); }
extern "C" SEntry* __fastcall EraseButton(SMap* self, int, SEntry* at) { CHECK(self == &g_self.Buttons); Note("eraseButton%ld", at - g_entries, 0, 0); return at; }
extern "C" long* __fastcall EraseOrder(SOrder* self, int, long* at) { CHECK(self == &g_self.Received); Note("eraseOrder%ld", at - g_order, 0, 0); return at; }
extern "C" void __fastcall Cycle(void* self, int, unsigned long forward) { CHECK(self == &g_self); Note("cycle%ld:%ld", (unsigned char)forward, g_self.Row, 0); }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@PeekManager@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetNumberOfAssignableSpecialMoveButtons@CGamePlayerInterface@@QBEJXZ=@NumberOfButtons@4")
#pragma comment(linker, "/alternatename:?GetNumAssignableSpecialMoveButtons@CTCInventoryAbilities@@QBEJXZ=@NumAssignable@4")
#pragma comment(linker, "/alternatename:?SetAbilityToButton@CTCInventoryAbilities@@QAEXW4EHeroAbility@@J_N@Z=@SetToButton@20")
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@JW4EHeroAbility@@@std@@V?$allocator@U?$pair@JW4EHeroAbility@@@std@@@2@@std@@QAEPAU?$pair@JW4EHeroAbility@@@2@PAU32@@Z=@EraseButton@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEPAW4EHeroAbility@@PAW43@@Z=@EraseOrder@12")
#pragma comment(linker, "/alternatename:?CycleAssignedAbilities@CTCInventoryAbilities@@QAEX_N@Z=@Cycle@12")
extern "C" void __fastcall Function(SAbilities* self, int, long ability, unsigned long available, unsigned long reassign);
#pragma comment(linker, "/alternatename:@Function@20=?SetAbilityAsAvailable@CTCInventoryAbilities@@QAEXW4EHeroAbility@@_N1@Z")
static void Start(const char* order, const char* buttons)                      // one digit for each ability; buttons: pairs button, ability
{
    int i; memset(&g_self, 0, sizeof(g_self)); g_self.Initialised = 1; for (i = 0; i < 30; ++i) { g_levels[i].Button = -1; g_levels[i].Ability = 1000 + i; }
    for (i = 0; order[i]; ++i) g_order[i] = order[i] - '0'; g_self.Received.First = g_order; g_self.Received.Last = g_order + i; g_self.Received.Capacity = g_order + 10; for (; i < 10; ++i) g_order[i] = g_behind;
    for (i = 0; buttons[2 * i]; ++i) { g_entries[i].Button = buttons[2 * i] - '0'; g_entries[i].Ability = buttons[2 * i + 1] - '0'; } g_entries[i].Button = 0; g_entries[i].Ability = 0; g_self.Buttons.First = g_entries; g_self.Buttons.Last = g_entries + i; g_self.Buttons.Capacity = g_entries + 9;
    g_self.Levels = g_levels; g_assignable = 3; g_buttons = 3; g_self.Row = 1;
}
static void Run(long ability, bool available, bool reassign, long level, const char* log, const char* order, int tutorial)
{
    long before = g_levels[ability].Button; char now[12]; int i, n = g_self.Received.Last - g_order;
    Function(&g_self, 0, ability, available, reassign); EXPECT(log);
    CHECK(g_levels[ability].Button == level && g_levels[ability].Ability == 1000 + ability && g_self.Tutorial == tutorial);
    for (i = 0; i < 30; ++i) CHECK(i == ability || g_levels[i].Button == -1); for (i = 0; i < n; ++i) now[i] = (char)('0' + g_order[i]); now[n] = 0; for (; i < 10; ++i) CHECK(g_order[i] == g_behind);
    if (strcmp(now, order)) { CHECK(!"order"); printf("   order %s, expected %s (level before %ld)\n", now, order, before); }
    if (!reassign) CHECK(g_self.Row == 1);
}
int main()
{
    static const long behind[4] = { 0, 6, 7, 8 };
    for (int k = 0; k < 4; ++k) {
        g_behind = behind[k];
        // before the start only the level changes
        Start("00", ""); g_self.Initialised = 0; Run(7, true, false, 0, "", "00", 0); g_levels[7].Button = 4; Run(7, true, false, 4, "", "00", 0); Run(7, false, false, -1, "", "00", 0); Run(7, false, false, -1, "", "00", 0);
        // new: the first empty place, the first free button
        Start("5060", "0516"); Run(7, true, false, 0, "button2:7,1 ", "5760", 0); Start("0", ""); Run(7, true, false, 0, "button0:7,1 ", "7", 0);
        Start("500", "0525"); Run(7, true, false, 0, "button1:7,1 ", "570", 0); Start("500", "1525"); Run(7, true, false, 0, "button0:7,1 ", "570", 0);      // a gap between the buttons, one before them
        Start("560", "051628"); Run(7, true, false, 0, "", "567", 0);              // no free button; as many abilities as assignable
        Start("5680", "051628"); Run(7, true, false, 0, "", "5687", 1); Start("5680", "05"); g_buttons = 0; g_assignable = 4; Run(7, true, false, 0, "", "5687", 0);                                             // more than assignable: the tutorial
        // no empty place: over the second of two equal ones; without such a pair nothing
        Start("56859", ""); g_assignable = 9; Run(7, true, false, 0, "button0:7,1 ", "56879", 0); Start("5688", ""); g_assignable = 9; Run(7, true, false, 0, "button0:7,1 ", "5687", 0); Start("5665", ""); g_assignable = 9; Run(7, true, false, 0, "button0:7,1 ", "5667", 0);
        Start("568", ""); Run(7, true, false, 0, "button0:7,1 ", "568", 0); Start("5", ""); Run(7, true, false, 0, "button0:7,1 ", "5", 0); Start("", ""); Run(7, true, false, 0, "button0:7,1 ", "", 0);
        // available already: nothing but the level, which stays
        Start("0", ""); g_levels[7].Button = 3; Run(7, true, false, 3, "", "0", 0); Start("0", ""); g_levels[7].Button = 0; Run(7, true, false, 0, "", "0", 0);
        // lost: off its button and out of the order; not lost when it was not there
        Start("5670", "051727"); g_levels[7].Button = 2; Run(7, false, false, -1, "eraseButton1 eraseOrder2 ", "5670", 0); Start("5670", "05"); g_levels[7].Button = 0; Run(7, false, false, -1, "eraseOrder2 ", "5670", 0);
        Start("560", "0517"); g_levels[7].Button = 2; Run(7, false, false, -1, "eraseButton1 ", "560", 0); Start("5670", "0517"); Run(7, false, false, -1, "", "5670", 0);
        // the assigned row: one page back, not below the first
        Start("0", ""); g_levels[7].Button = 1; g_self.Row = 5; Run(7, true, true, 1, "cycle1:2 ", "0", 0); g_self.Row = 1; Run(7, true, true, 1, "cycle1:-2 ", "0", 0); g_self.Row = -2; Run(7, true, true, 1, "cycle1:-3 ", "0", 0); g_self.Initialised = 0; g_self.Row = 0; Run(7, true, true, 1, "cycle1:-3 ", "0", 0);
        Start("", ""); g_assignable = 0; Run(7, true, false, 0, "button0:7,1 ", "", 0);                                                           // an empty order counts nothing
    }
    printf(g_fails ? "005f6bd6_TEST FAIL\n" : "005f6bd6_TEST PASS\n");
    return g_fails ? 1 : 0;
}
