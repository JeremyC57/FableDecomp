// Behaviour test for 0x005B425B CTCInventoryClothing::ResetMannequin(), linked with the row's own object: the clothing that the owner wears is read into a list,
// the mannequin's clothing comes off and every piece of the list goes on, in its order. Nothing happens without a mannequin or when one of the two has no such component.
#pragma comment(linker, "/alternatename:@Row@8=?ResetMannequin@CTCInventoryClothing@@QAEXXZ")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
#pragma comment(linker, "/alternatename:?GetAppearanceModifierList@CTCHeroAttachableAppearanceModifiers@@QBEXAAV?$list@JV?$allocator@J@std@@@std@@W4EHeroAttachableAppearanceModifierType@@@Z=@Worn@16")
#pragma comment(linker, "/alternatename:?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z=@TakeOff@12")
#pragma comment(linker, "/alternatename:?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@PutOn@12")
#pragma comment(linker, "/alternatename:??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ=@ListEnd@8")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_line = 0; static char g_log[400];
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } g_log[0] = 0; }
static void Say(const char* what, long n) { char b[40]; sprintf(b, "%s%ld ", what, n); strcat(g_log, b); }
struct SRow { long Type; void* Part; };
struct SHero { char Pad[0x20]; char Bits[0x24]; SRow* First; SRow* Last; SRow* End; };   // CThing: the parts it has +0x20, their map +0x44
struct SLink { SLink* Next; SLink* Previous; long Value; };                  // the node of list<long>
struct SClothing { void* Slots; SHero* Thing; char Pad8[0x150]; SHero* Mannequin; char Pad15c[0x14]; };   // ParentThing +0x04, PMannequin +0x158
static SHero g_thing[2]; static bool g_has[2]; static int g_look[2]; static SClothing g_self; static long g_worn[4]; static int g_count, g_lists;
extern "C" bool __fastcall Has(void* bits, int, unsigned int type) { NEED(type == 0x5e); for (int i = 0; i < 2; ++i) if (bits == g_thing[i].Bits) { Say("ask", i); return g_has[i]; } NEED(false); return false; }   // 0x00410DE0
extern "C" void __fastcall Worn(void* self, int, SLink** list, long kind)                                                                 // 0x00706800
{
    NEED(self == &g_look[0]); Say("worn", kind); SLink* h = *list; NEED(h->Next == h && h->Previous == h); ++g_lists;
    for (int i = 0; i < g_count; ++i) { SLink* n = (SLink*)malloc(sizeof(SLink)); n->Value = g_worn[i]; n->Next = h; n->Previous = h->Previous; h->Previous->Next = n; h->Previous = n; }
}
extern "C" void __fastcall ListEnd(SLink** list, int) { SLink* h = *list; SLink* n = h->Next; int k = 0; while (n != h) { SLink* next = n->Next; free(n); n = next; ++k; } free(h); NEED(k == g_count); --g_lists; }   // 0x0042AB73
extern "C" void __fastcall TakeOff(void* self, int, long kind) { NEED(self == &g_look[1]); Say("off", kind); }                           // 0x00706640
extern "C" void __fastcall PutOn(void* self, int, long def) { NEED(self == &g_look[1]); Say("on", def); }                                // 0x00706950
extern "C" void __fastcall Row(void* self, int);
int main()
{
    static int other; static SRow rows[2][3]; int i;
    for (i = 0; i < 2; ++i) { rows[i][0].Type = 3; rows[i][1].Type = 0x5e; rows[i][2].Type = 0x70; rows[i][0].Part = rows[i][2].Part = &other; rows[i][1].Part = &g_look[i]; g_thing[i].First = rows[i]; g_thing[i].Last = g_thing[i].End = rows[i] + 3; }
    g_worn[0] = 11; g_worn[1] = 0; g_worn[2] = -13; g_worn[3] = 14; g_self.Thing = &g_thing[0]; g_has[0] = g_has[1] = true;
    g_count = 4; Row(&g_self, 0); Expect("", __LINE__);                      // no mannequin
    g_self.Mannequin = &g_thing[1];
    Row(&g_self, 0); Expect("ask0 ask1 worn2 off2 on11 on0 on-13 on14 ", __LINE__); NEED(g_lists == 0);
    g_count = 1; Row(&g_self, 0); Expect("ask0 ask1 worn2 off2 on11 ", __LINE__); NEED(g_lists == 0);
    g_count = 0; Row(&g_self, 0); Expect("ask0 ask1 worn2 off2 ", __LINE__); NEED(g_lists == 0);   // the owner wears nothing
    g_has[1] = false; Row(&g_self, 0); Expect("ask0 ask1 ", __LINE__);
    g_has[0] = false; g_has[1] = true; Row(&g_self, 0); Expect("ask0 ", __LINE__); NEED(g_lists == 0);
    if (g_line) { printf("FAIL line %d\n", g_line); return 1; }
    printf("005b425b_TEST PASS\n"); return 0;
}
