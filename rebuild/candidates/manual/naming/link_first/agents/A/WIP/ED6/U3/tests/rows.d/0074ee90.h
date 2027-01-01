//T CTCContainerRewardHero::RewardHeroWithItems with a filled container: gold and things go to the hero; the two dummy things become the ones of the day or, for the resurrection, 20 gold; the container is empty afterwards
//P heap string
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
//A 00686d40 Players 4
//A 00449970 MainPlayer 4
//A 00487dc0 Controlled 4
//A 0044c6b0 Manager 0
//A 009ad410 IndexOf 12
//A 007cbdc0 Gold 4
//A 0074e280 Potion 4
//A 0074e460 Resurrection 4
//A 0057b327 AddMoney 16
//A 007ca9e0 Give 20
//A 0074fb20 Erase 16
//A 0074fe50 Push 12
//A 004e34b2 EndItems 4
extern "C" int __fastcall Function(void* self);
//OWN 4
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
