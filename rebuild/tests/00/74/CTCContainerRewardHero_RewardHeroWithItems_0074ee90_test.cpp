// Behaviour test for 0x0074EE90, CTCContainerRewardHero::RewardHeroWithItems with a filled container: gold and things go to the hero; the two dummy things become the ones of the day or, for the resurrection, 20 gold; the container is empty afterwards. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StrCopy@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StrMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StrDtor@4")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?CreateNewObject@CTCContainerRewardHero@@AAEPAVCThingObject@@JABVC3DVector@@0ABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetRandomObject@CObjectFamilyDef@@QBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?at@?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@QBEABVCDefIndex@@I@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:_abort=_NeverCalled")
#pragma comment(linker, "/alternatename:_puts=_NeverCalled")
struct Item { int Index; Str Name; }; struct Entry { int Kind; void* Part; }; struct Thing { char Head[0x20]; unsigned int Parts[9]; Vec Map; char Rest[0x41]; unsigned char State; char More[6]; }; struct Container { void* Table; Thing* Parent; int Base; Vec Items; };
static char g_manager[4], g_player[4], g_players[4], g_gold[4], g_stats[4], g_receive[4]; static Thing g_hero, g_box; static Container g_self; static int g_has_hero, g_amount, g_potion, g_resurrection, g_added, g_add_calls, g_given, g_gives; static Item g_got[16];
extern "C" void* __fastcall Players(void* self) { CHECK(self == &g_self); return g_players; }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == g_players); return g_player; }
extern "C" void* __fastcall Controlled(void* self) { CHECK(self == g_player); return g_has_hero ? &g_hero : 0; }
extern "C" void* __fastcall Manager() { return g_manager; }
extern "C" long __fastcall IndexOf(void* self, void*, const Str* name) { CHECK(self == g_manager); if (!strcmp(name->Text, "OBJECT_DYNAMIC_POTION_DUMMY")) return 501; CHECK(!strcmp(name->Text, "OBJECT_DYNAMIC_RESURRECTION_DUMMY")); return 502; }
extern "C" long __fastcall Gold(void* self) { CHECK(self == g_gold); return g_amount; }
extern "C" long __fastcall Potion(void* self) { CHECK(self == &g_self); return g_potion; }
extern "C" long __fastcall Resurrection(void* self) { CHECK(self == &g_self); return g_resurrection; }
extern "C" void __fastcall AddMoney(void* self, void*, long amount, bool show) { CHECK(self == g_stats && show && amount > 0); g_added += amount; ++g_add_calls; }
extern "C" void __fastcall Give(void* self, void*, const Vec* items, const void* from, bool show) { CHECK(self == g_receive && from == &g_box && show); ++g_gives; g_given = (items->Last - items->First) / 8; for (int i = 0; i < g_given; ++i) { g_got[i] = ((Item*)items->First)[i]; CHECK(g_got[i].Name.Text != GONE); } }
extern "C" Item* __fastcall Erase(Vec* v, void*, Item* first, Item* last) { CHECK(last == (Item*)v->Last && first == (Item*)v->First); for (Item* p = first; p != last; ++p) StrDtor(&p->Name); v->Last = (char*)first; return first; }
extern "C" void __fastcall Push(Vec* v, void*, const Item* x) { int n = (v->Last - v->First) / 8; Item* d = (Item*)malloc(8 * n + 8); if (n) memcpy(d, v->First, 8 * n); d[n].Index = x->Index; StrCopy(&d[n].Name, 0, &x->Name); free(v->First); v->First = (char*)d; v->Last = v->End = (char*)(d + n + 1); }
extern "C" void __fastcall EndItems(Vec* v) { for (Item* p = (Item*)v->First; p != (Item*)v->Last; ++p) StrDtor(&p->Name); free(v->First); v->First = 0; }
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@Players@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Manager@0")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
#pragma comment(linker, "/alternatename:?GetGold@CTCGold@@QBEJXZ=@Gold@4")
#pragma comment(linker, "/alternatename:?GetDynamicPotionDefIndex@CTCContainerRewardHero@@IBEJXZ=@Potion@4")
#pragma comment(linker, "/alternatename:?GetDynamicResurrectionDefIndex@CTCContainerRewardHero@@IBEJXZ=@Resurrection@4")
#pragma comment(linker, "/alternatename:?AddMoney@CTCHeroStats@@QAEXJ_N@Z=@AddMoney@16")
#pragma comment(linker, "/alternatename:?GiveItems@CTCHeroReceiveItems@@QAEXABV?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@AAVCThing@@_N@Z=@Give@20")
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAEPAU?$pair@JVCCharString@@@2@PAU32@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAEXABU?$pair@JVCCharString@@@2@@Z=@Push@12")
#pragma comment(linker, "/alternatename:??1?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAE@XZ=@EndItems@4")
extern "C" int __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?RewardHeroWithItems@CTCContainerRewardHero@@QAE_NXZ")
int main()
{
    CHECK(sizeof(Item) == 8 && &((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Map == (Vec*)0x44); static Entry hero_map[3] = { { 4, g_stats }, { 0x23, 0 }, { 0xCB, g_receive } }, box_map[2] = { { 8, 0 }, { 0xCC, g_gold } }; int rich = 0, none = 0;
    for (int turn = 0; turn < 6000; ++turn) {
        FreshHeap(); g_strings = g_added = g_add_calls = g_given = g_gives = 0; memset(&g_hero, 0, sizeof g_hero); memset(&g_box, 0, sizeof g_box); g_has_hero = Random(12) != 0; bool dead = Random(12) == 0, able = Random(12) != 0, gold = Random(2) != 0;
        g_hero.State = (unsigned char)(0xFE | dead); g_hero.Parts[6] = able << 11; g_hero.Parts[0] = 0x10; g_hero.Map.First = (char*)hero_map; g_hero.Map.Last = g_hero.Map.End = (char*)(hero_map + 3); g_box.Parts[6] = gold << 12; g_box.Map.First = (char*)box_map; g_box.Map.Last = g_box.Map.End = (char*)(box_map + 2);
        g_amount = Random(3) * Random(100); g_potion = Random(3) ? 600 + Random(9) : Random(2) - 1; g_resurrection = Random(2) ? 700 + Random(9) : Random(2) - 1; int n = 1 + Random(8), i, m = 0, want_gold = gold ? g_amount : 0; Item want[8], *c = (Item*)malloc(8 * n + 8);
        for (i = 0; i < n; ++i) { int kind = i ? Random(4) : 3; c[i].Index = kind == 0 ? 501 : kind == 1 ? 502 : 1 + Random(400); StrMake(&c[i].Name, 0, g_text[Random(6)], 0); int to = kind == 0 ? g_potion : kind == 1 ? g_resurrection : c[i].Index; if (to > 0) { want[m].Index = to; want[m++].Name.Text = c[i].Name.Text; } else if (kind == 1) want_gold += 20; }
        g_self.Parent = &g_box; g_self.Items.First = (char*)c; g_self.Items.Last = (char*)(c + n); g_self.Items.End = (char*)(c + n + 1); int got = Function(&g_self) & 0xFF;
        if (!g_has_hero || dead || !able) { ++none; CHECK(!got && !g_gives && !g_add_calls && g_self.Items.Last == (char*)(c + n) && g_strings == n); Erase(&g_self.Items, 0, c, c + n); }
        else { CHECK(got == 1 && g_self.Items.First == (char*)c && g_self.Items.Last == (char*)c && g_gives == 1 && g_given == m && g_added == want_gold && g_add_calls == (want_gold > 0)); if (g_given == m) for (i = 0; i < m; ++i) CHECK(g_got[i].Index == want[i].Index && g_got[i].Name.Text == want[i].Name.Text); rich += want_gold > 0; }
        CHECK(g_strings == 0); free(c); HeapIsEmpty(); if (g_fails > 10) break;
    }
    CHECK(rich > 1500 && none > 500);
    printf(g_fails ? "0074ee90_TEST FAIL\n" : "0074ee90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
