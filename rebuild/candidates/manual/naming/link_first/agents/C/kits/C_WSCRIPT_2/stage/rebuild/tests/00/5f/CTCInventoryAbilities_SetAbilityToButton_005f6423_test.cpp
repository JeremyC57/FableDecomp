// Behaviour test for 0x005F6423: CTCInventoryAbilities::SetAbilityToButton(EHeroAbility, long, bool)
// linked with the row's own object; push_back, erase and Sort of the button map are the test's own functions.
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

struct SAbilities { char Head[0x16C]; SMap Buttons; char Tail[16]; };
static SAbilities g_self;
extern "C" SEntry* __fastcall Erase(SMap* self, int, SEntry* at) { CHECK(self == &g_self.Buttons && at >= self->First && at < self->Last); Note("erase%ld", at - self->First, 0, 0); for (SEntry* p = at; p + 1 < self->Last; ++p) *p = p[1]; --self->Last; return at; }
extern "C" void __fastcall PushBack(SMap* self, int, const SEntry* e) { CHECK(self == &g_self.Buttons && self->Dirty == 0); Note("push%ld:%ld", e->Button, e->Ability, 0); *self->Last++ = *e; }
extern "C" void __fastcall SortMap(SMap* self) { CHECK(self == &g_self.Buttons && self->Dirty == 1); Log("sort"); self->Dirty = 0; }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@JW4EHeroAbility@@@std@@V?$allocator@U?$pair@JW4EHeroAbility@@@std@@@2@@std@@QAEPAU?$pair@JW4EHeroAbility@@@2@PAU32@@Z=@Erase@12")
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@JW4EHeroAbility@@@std@@V?$allocator@U?$pair@JW4EHeroAbility@@@std@@@2@@std@@QAEXABU?$pair@JW4EHeroAbility@@@2@@Z=@PushBack@12")
#pragma comment(linker, "/alternatename:?Sort@?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEXXZ=@SortMap@4")
extern "C" void __fastcall Function(SAbilities* self, int, long ability, long button, unsigned long flag);
#pragma comment(linker, "/alternatename:@Function@20=?SetAbilityToButton@CTCInventoryAbilities@@QAEXW4EHeroAbility@@J_N@Z")
static const char* Dump() { static char t[200]; t[0] = 0; for (SEntry* p = g_self.Buttons.First; p != g_self.Buttons.Last; ++p) sprintf(t + strlen(t), "%ld:%ld ", p->Button, p->Ability); return t; }
static void Run(long ability, long button, const char* log, const char* after)
{
    static const SEntry start[3] = { { 1, 11 }, { 3, 13 }, { 5, 15 } };
    memset(&g_self, 0x5A, sizeof(g_self)); memcpy(g_entries, start, sizeof(start)); g_entries[3].Button = 99; g_entries[3].Ability = 98; g_self.Buttons.First = g_entries; g_self.Buttons.Last = g_entries + 3; g_self.Buttons.Capacity = g_entries + 9; g_self.Buttons.Dirty = 0;
    Function(&g_self, 0, ability, button, 0); EXPECT(log); if (strcmp(Dump(), after)) { CHECK(!"map"); printf("   map %s, expected %s\n", Dump(), after); }
    CHECK(g_self.Buttons.Dirty == 0); for (int i = 0; i < 0x16C; ++i) CHECK(g_self.Head[i] == 0x5A); for (i = 0; i < 16; ++i) CHECK(g_self.Tail[i] == 0x5A);
}
int main()
{
    // the null ability clears the button
    Run(0, 1, "erase0 ", "3:13 5:15 "); Run(0, 5, "erase2 ", "1:11 3:13 "); Run(0, 2, "", "1:11 3:13 5:15 "); Run(0, 9, "", "1:11 3:13 5:15 "); Run(0, -1, "", "1:11 3:13 5:15 ");
    // a new ability: over the one on the button, or a new entry
    Run(20, 3, "", "1:11 3:20 5:15 "); Run(20, 2, "push2:20 sort ", "1:11 3:13 5:15 2:20 "); Run(20, 7, "push7:20 sort ", "1:11 3:13 5:15 7:20 ");
    // an ability that is on another button leaves it
    Run(13, 1, "erase1 ", "1:13 5:15 "); Run(15, 3, "erase2 ", "1:11 3:15 "); Run(11, 2, "erase0 push2:11 sort ", "3:13 5:15 2:11 "); Run(13, 3, "erase1 push3:13 sort ", "1:11 5:15 3:13 ");
    printf(g_fails ? "005f6423_TEST FAIL\n" : "005f6423_TEST PASS\n");
    return g_fails ? 1 : 0;
}
