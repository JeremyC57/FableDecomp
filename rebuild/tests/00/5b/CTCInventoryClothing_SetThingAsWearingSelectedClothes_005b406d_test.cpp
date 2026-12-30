// Behaviour test for 0x005B406D CTCInventoryClothing::SetThingAsWearingSelectedClothes(CThing&), linked with the row's own object: all clothing comes off
// the thing, then the item of every selected suit part goes on, in the order of the map, where one is selected (its number is above 0).
#pragma comment(linker, "/alternatename:@Row@12=?SetThingAsWearingSelectedClothes@CTCInventoryClothing@@AAEXAAVCThing@@@Z")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
#pragma comment(linker, "/alternatename:?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z=_Next")
#pragma comment(linker, "/alternatename:?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z=@TakeOff@12")
#pragma comment(linker, "/alternatename:?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@PutOn@12")
#include <stdio.h>
#include <string.h>
static int g_line = 0; static char g_log[400];
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } g_log[0] = 0; }
static void Say(const char* what, long n) { char b[40]; sprintf(b, "%s%ld ", what, n); strcat(g_log, b); }
struct SRow { long Type; void* Part; };
struct SHero { char Pad[0x20]; char Bits[0x24]; SRow* First; SRow* Last; SRow* End; };   // CThing: the parts it has +0x20, their map +0x44
struct SItem { bool Black; SItem* Parent; SItem* Left; SItem* Right; long Part; long Def; };
struct SClothing { char Pad[0x140]; SItem* Header; unsigned long Count; char Pad148[0x28]; };   // CurrentClothingSelected +0x140
static SHero g_hero; static SClothing g_self; static bool g_has; static int g_look;
extern "C" bool __fastcall Has(void* bits, int, unsigned int type) { NEED(bits == g_hero.Bits && type == 0x5e); return g_has; }             // 0x00410DE0
extern "C" SItem* __cdecl Next(SItem* n)                                                                                                 // 0x004292C0
{
    if (n->Right) { n = n->Right; while (n->Left) n = n->Left; return n; }
    SItem* p = n->Parent; while (n == p->Right) { n = p; p = p->Parent; } return n->Right != p ? p : n;
}
extern "C" void __fastcall TakeOff(void* self, int, long kind) { NEED(self == &g_look); Say("off", kind); }                              // 0x00706640
extern "C" void __fastcall PutOn(void* self, int, long def) { NEED(self == &g_look); Say("on", def); }                                   // 0x00706950
extern "C" void __fastcall Row(void* self, int, SHero* thing);
static void Hang(SItem& i, SItem* parent, SItem* left, SItem* right, long part, long def) { i.Black = true; i.Parent = parent; i.Left = left; i.Right = right; i.Part = part; i.Def = def; }
int main()
{
    static int other; static SRow rows[3] = { { 3, &other }, { 0x5e, &g_look }, { 0x70, &other } }; g_hero.First = rows; g_hero.Last = g_hero.End = rows + 3;
    static SItem h, i[5]; Hang(h, &i[3], &i[0], &i[4], 0, 40); Hang(i[3], &h, &i[1], &i[4], 60, 40); Hang(i[1], &i[3], &i[0], &i[2], 20, 1); Hang(i[0], &i[1], 0, 0, 40, 0); Hang(i[2], &i[1], 0, 0, 20, -50); Hang(i[4], &i[3], 0, 0, 7, 21); h.Black = false;
    g_self.Header = &h; g_self.Count = 5; g_has = true;
    Row(&g_self, 0, &g_hero); Expect("off2 on1 on40 on21 ", __LINE__);
    i[0].Def = 9; i[4].Def = 0; Row(&g_self, 0, &g_hero); Expect("off2 on9 on1 on40 ", __LINE__);
    h.Left = h.Right = &h; h.Parent = 0; g_self.Count = 0; Row(&g_self, 0, &g_hero); Expect("off2 ", __LINE__);   // nothing selected
    g_has = false; Row(&g_self, 0, &g_hero); Expect("", __LINE__);                                               // a thing without the component
    if (g_line) { printf("FAIL line %d\n", g_line); return 1; }
    printf("005b406d_TEST PASS\n"); return 0;
}
