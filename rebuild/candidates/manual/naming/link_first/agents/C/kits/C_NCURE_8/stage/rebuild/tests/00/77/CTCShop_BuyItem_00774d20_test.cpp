// Links the row's object: CTCShop::BuyItem. The ware goes into Stock (+0x34; an unknown one comes from the default stock, none there: nothing happens), its
// quantity and its greatest stock (not below 0) grow; a ware that may be shown goes to the first free place; the hero gets experience from the profit and
// morality from a donation. The engine is bound here (GetFreeSaleItemPlaces is this object's own copy); the test compares with a plain model.
#include <cstdio>
#include <cmath>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
static long g_ifaces[8][2]; static int g_ifaceCount;
static void Interface(unsigned char* thing, long (*map)[2], int n, const long* types, void* const* components)      // the interface map (+0x44) of a thing and its bits (+0x20)
{
    int i; std::memset(thing + 0x20, 0, 0x24); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = map + n;
    for (i = 0; i < n; ++i) { map[i][0] = types[i]; map[i][1] = (long)components[i]; thing[0x20 + types[i] / 8] |= 1 << (types[i] % 8); }
}
struct Item { float Quantity, PriceMultiplier, MaxStock; long Rest[4]; };
struct Node { long Colour; Node *Up, *Left, *Right; long Key; Item Value; };
struct Place { float Pos[3]; long Rest[6]; };
class CThing; class CThingFilter_IsNot { public: void* Thing; }; class CThingFilter_In3DRange { public: float Pos[3], Radius; };
template <class A, class B> class CFilter_Bind2 { public: const A* First; const B* Second; };
class CThingSearchTools { public: template <class F, class T> bool GetPFirstThing(const F& filter, T** result) const; };
extern "C" void __fastcall Row(void* self, int, long def);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?BuyItem@CTCShop@@QAEXJ@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_GameComponent")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@SubDef@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=@Rebalance@8")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?AddSaleItemPlacesFromThing@CTCShop@@QAEXPBVCThing@@@Z=@AddPlaces@12")
#pragma comment(linker, "/alternatename:?SetMorality@CTCHeroStats@@QAEXJ@Z=@SetMorality@12")
#pragma comment(linker, "/alternatename:?GetMoralityMax@CTCHeroStats@@QBEJXZ=@MoralityMax@8")
#pragma comment(linker, "/alternatename:?GetMoralityPercentage@CTCHeroStats@@QBEMXZ=@Percentage@8")
#pragma comment(linker, "/alternatename:?GetCurrentBasicPrice@CTCShop@@QBEMJJ@Z=@BasicPrice@16")
#pragma comment(linker, "/alternatename:?AddTrainableStatExperience@CTCHeroExperience@@QAEXW4EHeroExperienceStatCategory@@J@Z=@Experience@16")
#pragma comment(linker, "/alternatename:?GetCurrentBuyPrice@CTCShop@@QBEJJJ@Z=@BuyPrice@16")
#pragma comment(linker, "/alternatename:?GetBoughtPrice@CTCInventoryBase@NInventory@@QBEJJ@Z=@Bought@12")
#pragma comment(linker, "/alternatename:?GetInventoryType@CTCInventoryItem@@SI?AW4ETCInterfaceType@@J@Z=@KindOf@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@HeroOf@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@8")
#pragma comment(linker, "/alternatename:?AddSaleItem@CTCShop@@QAEXJABUGoodsPlace@1@@Z=@AddSale@16")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@ManagerOf@8")
#pragma comment(linker, "/alternatename:?FindDefaultStockItem@CTCShop@@QBEPBVCShopItem@@J@Z=@Default@12")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
static Def g_shopThing, g_shopItem, g_wares[8], g_shopDefs[2], g_stock[8]; static bool g_hasStock[8]; static long g_index[18]; static unsigned char g_self[0x60], g_thing[0x100], g_hero[0x100]; static char g_manager, g_world0, g_players, g_player, g_experience, g_inventory, g_stats; static void* g_world[12]; static void* g_game[12];
static Place g_places[4], g_floor[4]; static int g_placeCount, g_sales; static bool g_blocked[4]; static Place g_sold; static const Item* g_default; static void* g_heroNow; static long g_bought, g_buyPrice, g_max, g_morality, g_gain; static int g_gains, g_moralities, g_finds; static float g_basic, g_percentage;
extern "C" { void* GameComponent; } static long g_def;
static long* __fastcall FindSub(Def* self, int, const char** name)
{
    if (std::strcmp(*name, "CShopDef") == 0) { CHECK(self == &g_shopThing || self == &g_shopItem); return g_index + (self == &g_shopItem); }
    CHECK(self == g_wares + g_def && std::strcmp(*name, "CStockItemDef") == 0); return g_hasStock[g_def] ? g_index + 2 + g_def : 0;
}
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, long index) { CHECK(self == &g_manager && (index == 0xBEEF || index == g_def)); *result = index == 0xBEEF ? &g_shopItem : g_wares + index; ++(*result)->References; return result; }
extern "C" Def** __fastcall SubDef(void* self, int, Def** result, long index) { index -= 100; CHECK(self == (index == 0 ? &g_shopThing : index == 1 ? &g_shopItem : g_wares + index - 2)); *result = index < 2 ? g_shopDefs + index : g_stock + index - 2; ++(*result)->References; return result; }
extern "C" void* __fastcall ManagerOf(void* self, int) { CHECK(self == g_self); return &g_manager; }
extern "C" const Item* __fastcall Default(void* self, int, long def) { CHECK(self == g_self && def == g_def); ++g_finds; return g_default; }
extern "C" void __fastcall AddPlaces(void* self, int, const void* thing) { CHECK(self == g_self && thing == g_thing && At<Place*>(g_self, 0x2C) == g_floor); std::memcpy(g_floor, g_places, sizeof(g_floor)); At<Place*>(g_self, 0x2C) = g_floor + g_placeCount; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return g_world; }
template <> bool CThingSearchTools::GetPFirstThing(const CFilter_Bind2<CThingFilter_IsNot, CThingFilter_In3DRange>& filter, CThing** result) const
{ int i = (int)filter.Second->Pos[0] / 10; CHECK((void*)this == &g_world0 && result != 0 && filter.First->Thing == g_thing && filter.Second->Radius == 0.2f && i >= 0 && i < g_placeCount && std::memcmp(filter.Second->Pos, g_places[i].Pos, 12) == 0); return g_blocked[i]; }
extern "C" void __fastcall AddSale(void* self, int, long def, const Place* place) { CHECK(self == g_self && def == g_def); ++g_sales; g_sold = *place; }
extern "C" void* __fastcall MainPlayer(void* self, int) { CHECK(self == &g_players); return &g_player; }
extern "C" void* __fastcall HeroOf(void* self, int) { CHECK(self == &g_player); return g_heroNow; }
extern "C" long __fastcall KindOf(long def) { CHECK(def == g_def); return 0x21; }
extern "C" long __fastcall Bought(void* self, int, long def) { CHECK(self == &g_inventory && def == g_def); return g_bought; }
extern "C" long __fastcall BuyPrice(void* self, int, long def, long count) { CHECK(self == g_self && def == g_def && count == 1); return g_buyPrice; }
extern "C" float __fastcall BasicPrice(void* self, int, long def, long count) { CHECK(self == g_self && def == g_def && count == 1); return g_basic; }
extern "C" void __fastcall Experience(void* self, int, long skill, long amount) { CHECK(self == &g_experience && skill == 1); ++g_gains; g_gain = amount; }
extern "C" float __fastcall Percentage(void* self, int) { CHECK(self == &g_stats); return g_percentage; }
extern "C" long __fastcall MoralityMax(void* self, int) { CHECK(self == &g_stats); return g_max; }
extern "C" void __fastcall SetMorality(void* self, int, long morality) { CHECK(self == &g_stats); ++g_moralities; g_morality = morality; }
extern "C" void __fastcall Rebalance(Node* node, Node** root) { node->Colour = node == *root; }      // the root black, the others red: a search tree that is not balanced
static Node g_header; static Node* Find(long key) { Node* n = g_header.Up; while (n && n->Key != key) n = key < n->Key ? n->Left : n->Right; return n; }
static unsigned long g_dice = 4242; static int Dice(int n) { g_dice = g_dice * 1664525 + 1013904223; return (int)((g_dice >> 8) % n); }
int main()
{
    static const long types[4] = { 4, 0x21, 0x68, 0x90 }; static long map[4][2]; void *table[24], *parts[4]; int c, i, room = Live(), shown = 0, given = 0, refused = 0; size_t used = g_used;
    for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub; for (i = 0; i < 18; ++i) g_index[i] = 100 + i; g_world[8] = &g_world0; GameComponent = g_game; g_game[7] = &g_players; parts[0] = &g_stats; parts[1] = &g_inventory; parts[2] = &g_experience; parts[3] = &g_world0;
    for (c = 0; c < 6000; ++c) {
        long stocked = 0, kept = g_count, gold = Dice(500); bool stats = Dice(6) != 0, bag = Dice(4) != 0, learns = Dice(6) != 0, dead = Dice(8) == 0, there, show; Item fallback, was, *now; Node* n; float change = (float)(Dice(9) - 5), max; Def *shop0 = g_shopDefs, *shop = g_shopDefs + 1;
        g_header.Colour = 0; g_header.Up = 0; g_header.Left = g_header.Right = &g_header; g_def = Dice(8);
        for (i = 0; i < 5; ++i) { long key = Dice(8); Node *up = &g_header, *at = g_header.Up; bool left = true; if (Find(key)) continue; n = (Node*)malloc(sizeof(Node)); std::memset(n, 0x11 + (int)key, sizeof(Node)); n->Key = key; n->Left = n->Right = 0; n->Value.Quantity = (float)key; n->Value.MaxStock = (float)Dice(4);
            while (at) { up = at; left = key < at->Key; at = left ? at->Left : at->Right; } n->Up = up; if (up == &g_header) g_header.Up = g_header.Left = g_header.Right = n; else if (left) { up->Left = n; if (up == g_header.Left) g_header.Left = n; } else { up->Right = n; if (up == g_header.Right) g_header.Right = n; } n->Colour = up == &g_header; ++stocked; }
        std::memset(&fallback, 0x77, sizeof(fallback)); fallback.Quantity = 0.5f; fallback.MaxStock = 2.5f; g_default = Dice(5) ? &fallback : 0; n = Find(g_def); there = n != 0; was = there ? n->Value : fallback;
        std::memset(g_self, 0x5A, sizeof(g_self)); At<void*>(g_self, 4) = g_thing; At<Place*>(g_self, 0x28) = g_floor; At<Place*>(g_self, 0x2C) = g_floor + Dice(4); At<Place*>(g_self, 0x30) = g_floor + 4; At<void*>(g_self, 0x34) = &g_header; At<long>(g_self, 0x38) = stocked; At<long>(g_self, 0x4C) = gold;
        std::memset(g_thing, 0x5A, sizeof(g_thing)); At<void*>(g_thing, 0x70) = &g_shopThing; At<unsigned short>(g_thing, 0x8C) = 0xBEEF;
        g_placeCount = Dice(4); for (i = 0; i < 4; ++i) { std::memset(g_places + i, 0x21 + i, sizeof(Place)); g_places[i].Pos[0] = 10.0f * i + 3; g_places[i].Pos[1] = 50.0f + Dice(9); g_places[i].Pos[2] = 7.0f - i; g_blocked[i] = Dice(2) != 0; }
        { Def* all[4]; all[0] = &g_shopThing; all[1] = &g_shopItem; all[2] = shop0; all[3] = shop; for (i = 0; i < 4; ++i) { std::memset(all[i], 0, sizeof(Def)); all[i]->Table = table; all[i]->References = 1; } } g_shopThing.Manager = &g_shopThing; g_shopItem.Manager = &g_shopItem;
        std::memset(g_shopDefs, 0, 0); for (i = 0; i < 8; ++i) { std::memset(g_wares + i, 0, sizeof(Def)); std::memset(g_stock + i, 0, sizeof(Def)); g_wares[i].Table = g_stock[i].Table = table; g_wares[i].References = g_stock[i].References = 1; g_wares[i].Manager = g_wares + i; g_hasStock[i] = Dice(5) != 0; At<long>(g_stock + i, 0x28) = 40 + Dice(4); At<char>(g_stock + i, 0x3C) = Dice(4) != 0; }
        At<float>(shop0, 0x84) = change; At<float>(shop, 0x84) = 1000; At<float>(shop, 0xA4) = 42; At<long>(shop, 0xB0) = Dice(3) * 20; At<long>(shop, 0xB4) = Dice(4) ? 100 + Dice(3) * 50 : 0; At<float>(shop, 0xB8) = 0.25f * (1 + Dice(3)); At<float>(shop, 0xBC) = 0.5f + 0.25f * Dice(3); At<long>(shop0, 0xB4) = 1;
        std::memset(g_hero, 0x5A, sizeof(g_hero)); Interface(g_hero, map, 4, types, parts); if (!stats) g_hero[0x20] = 0; if (!bag) g_hero[0x24] = 0; if (!learns) g_hero[0x2D] = 0; g_hero[0x91] = dead ? 0xFF : 0xFE; g_heroNow = Dice(8) ? g_hero : 0;
        g_bought = Dice(60); g_buyPrice = Dice(200); g_basic = (float)Dice(260) + 0.25f; g_percentage = 0.125f * Dice(9); g_max = 1000 + Dice(3); g_sales = g_gains = g_moralities = g_finds = g_deletes = 0; g_strings = g_stringsGone = 0;
        Row(g_self, 0, g_def);
        n = Find(g_def); CHECK(g_finds == !there && g_strings == g_stringsGone && g_deletes == 0);
        for (i = 0; i < 8; ++i) CHECK(g_wares[i].References == 1 && g_stock[i].References == 1); CHECK(g_shopThing.References == 1 && g_shopItem.References == 1 && shop0->References == 1 && shop->References == 1);
        if (!there && !g_default) { ++refused; CHECK(n == 0 && At<long>(g_self, 0x38) == stocked && g_sales == 0 && g_gains == 0 && g_moralities == 0 && At<long>(g_self, 0x4C) == gold); }
        else {
            bool living = g_heroNow != 0 && !dead; long profit = g_buyPrice - (bag ? g_bought : 0); float value = g_basic; long low = At<long>(shop, 0xB0), high = At<long>(shop, 0xB4); bool donated = high > 0 && living && stats, moral = donated && value >= low;
            CHECK(n != 0 && At<long>(g_self, 0x38) == stocked + !there); if (!n) break; max = was.MaxStock + change; if (max < 0) max = 0; was.Quantity += 1; was.MaxStock = max; now = &n->Value; CHECK(std::memcmp(&was, now, sizeof(was)) == 0);
            show = g_hasStock[g_def] && At<long>(g_stock + g_def, 0x28) <= 42 && At<char>(g_stock + g_def, 0x3C); for (i = 0; i < g_placeCount && g_blocked[i]; ++i) ; CHECK(g_sales == (show && i < g_placeCount)); if (g_sales) { ++shown; CHECK(std::memcmp(&g_sold, g_places + i, sizeof(Place)) == 0); }
            CHECK(g_gains == (living && learns && profit > 0) && (!g_gains || g_gain == (profit < 40 ? 1 : profit / 20))); CHECK(At<long>(g_self, 0x4C) == (donated ? (long)((float)gold + value) : gold)); CHECK(g_moralities == moral);
            if (moral) {
                double most, grown, part, rest; long want; if (value > high) value = (float)high; value -= low - 1; most = std::pow((double)(high + 1 - low), (double)At<float>(shop, 0xBC)); grown = std::pow((double)value, (double)At<float>(shop, 0xBC));
                part = At<float>(shop, 0xB8) / most * grown; rest = 1.0 - (1.0 - g_percentage) * (1.0 - part); want = (long)(std::ceil(g_max * 2 * rest - 0.001) - g_max); CHECK(g_morality >= want && g_morality <= want + 1); ++given;
            }
        }
        for (i = kept; i < g_count; ++i) if (g_blocks[i].size == sizeof(Node)) g_blocks[i].live = false; CHECK(Live() == room && g_wrong == 0); g_count = kept; g_used = used; if (g_bad > 20) break;
    }
    CHECK(shown > 500 && given > 500 && refused > 100);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00774d20_TEST PASS\n");
    return 0;
}
