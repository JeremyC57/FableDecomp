// Links the row's object: CTCWife::FindAppropriateGift. Among the wares of the shops of the village (a building that lives, with a shop and bit 4 of the property of its
// definition) the first whose price lies nearest to the budget and not a quarter above it; no wedding ring and no gift of type 1. The budget is GiftGivingPriceValue
// (+0x70) times or divided by 1 + r * r. The gift goes to +0x74, its price is taken off. The functions of the engine are bound here; the test holds a plain model.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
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
struct Node { long Colour; Node *Up, *Left, *Right; long Key, Value; };
struct Map { Node* Header; unsigned int Count; long Compare; };
struct Link { Link *Next, *Previous; void* Table; void* Item; };
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?FindAppropriateGift@CTCWife@@AAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@SubDef@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@ItemDef@16")
#pragma comment(linker, "/alternatename:??1?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAE@XZ=@MapGone@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@ManagerOf@8")
#pragma comment(linker, "/alternatename:?GetStockList@CTCShop@@QBE?BV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@XZ=@Stock@12")
#pragma comment(linker, "/alternatename:?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ=@SimDef@12")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@Random@12")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@SeedOf@8")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@VillageOf@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
enum { WARES = 12, SHOPS = 4 };
static Def g_items[WARES], g_gifts[WARES], g_prices[WARES], g_sim[SHOPS]; static bool g_isGift[WARES]; static long g_index[2 * WARES]; static unsigned char g_self[0x100], g_thing[0x100], g_buildings[SHOPS][0x100], g_village[0x100]; static char g_member, g_world, g_manager, g_shops[SHOPS];
static Node g_headers[SHOPS], g_nodes[SHOPS][3]; static int g_ware[SHOPS][3], g_wares[SHOPS]; static bool g_noVillage, g_noSim[SHOPS]; static unsigned long g_seed; static float g_random; static int g_maps, g_mapsGone;
static long* __fastcall FindSub(Def* self, int, const char** name) { int i = self - g_items; bool gift = std::strcmp(*name, "CGiftDef") == 0; CHECK(i >= 0 && i < WARES && (gift || std::strcmp(*name, "CStockItemDef") == 0)); return gift ? g_isGift[i] ? g_index + i : 0 : g_index + WARES + i; }
extern "C" void* __fastcall ManagerOf(void* self, int) { CHECK(self == g_self); return &g_manager; }
extern "C" Def** __fastcall ItemDef(void* self, int, Def** result, long index) { CHECK(self == &g_manager && index >= 50 && index < 50 + WARES); *result = g_items + index - 50; ++(*result)->References; return result; }
extern "C" Def** __fastcall SubDef(void* self, int, Def** result, long index) { int i = index % 100; CHECK(self == g_items + i); *result = (index < 200 ? g_gifts : g_prices) + i; ++(*result)->References; return result; }
extern "C" Def** __fastcall SimDef(unsigned char* self, int, Def** result) { int i = (self - g_buildings[0]) / 0x100; CHECK((self[0x91] & 1) == 0); *result = g_noSim[i] ? 0 : g_sim + i; if (*result) ++g_sim[i].References; return result; }
extern "C" void* __fastcall GetItem(void* const* self, int) { return self[1]; }
extern "C" void* __fastcall VillageOf(void* self, int) { CHECK(self == &g_member); return g_noVillage ? 0 : g_village; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return &g_world; }
extern "C" unsigned long* __fastcall SeedOf(void* self, int) { CHECK(self == &g_world); return &g_seed; }
extern "C" unsigned long __fastcall Turn(unsigned long value) { return value >> 13 | value << 19; }
extern "C" float __fastcall Random(unsigned long* seed, int, float up) { CHECK(seed == &g_seed && up == 1.0f); return g_random; }
extern "C" Map* __fastcall Stock(char* self, int, Map* result) { int i = self - g_shops; CHECK(i >= 0 && i < SHOPS && g_maps == g_mapsGone); ++g_maps; result->Header = g_headers + i; result->Count = g_wares[i]; return result; }
extern "C" void __fastcall MapGone(Map* self, int) { CHECK(self->Header >= g_headers && self->Header < g_headers + SHOPS); ++g_mapsGone; }
static unsigned long g_dice = 12345; static int Dice(int n) { g_dice = g_dice * 1664525 + 1013904223; return (int)((g_dice >> 8) % n); }
static long Abs(long v) { return v < 0 ? -v : v; }
int main()
{
    void* table[24]; int c, i, k, gifts = 0; static const float randoms[4] = { 0, 0.5f, 1, 0.25f }; static long maps[SHOPS][2][2], ours[2][2];
    for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub; for (i = 0; i < WARES; ++i) { g_index[i] = 100 + i; g_index[WARES + i] = 200 + i; }
    for (c = 0; c < 4000; ++c) {
        static const long wife[2] = { 0x23, 0x60 }, shop[2] = { 0x23, 0x53 }; void* parts[2]; Link header, link[SHOPS]; int buildings = Dice(SHOPS + 1); bool member = Dice(12) != 0, turned; long price = Dice(4) ? 100 + Dice(900) : Dice(9) - 4, budget, best = 0, bestValue = 0x7FFFFFFF; unsigned long seed, was[64]; double spread;
        parts[0] = &g_member; parts[1] = &g_world; std::memset(g_thing, 0x5A, sizeof(g_thing)); Interface(g_thing, ours, 2, wife, parts); if (!member) { g_thing[0x24] &= ~8; }
        std::memset(g_self, 0x5A, sizeof(g_self)); At<void*>(g_self, 4) = g_thing; At<long>(g_self, 0x70) = price; At<long>(g_self, 0x74) = -5; g_noVillage = Dice(12) == 0; g_random = randoms[Dice(4)]; g_seed = seed = g_dice;
        seed = seed * 0x24A1 + 0x24DF; seed = seed >> 13 | seed << 19; turned = seed % 0xFFFFFFFF > 0x7FFFFFFF; spread = g_random * g_random + 1.0; budget = (long)(turned ? price * spread : price / spread);
        std::memset(g_village, 0x5A, sizeof(g_village)); At<void*>(g_village, 0x28) = &header; header.Next = header.Previous = &header; header.Item = 0;
        for (i = 0; i < WARES; ++i) {
            std::memset(g_items + i, 0, sizeof(Def)); std::memset(g_gifts + i, 0, sizeof(Def)); std::memset(g_prices + i, 0, sizeof(Def)); g_items[i].Table = g_gifts[i].Table = g_prices[i].Table = table; g_items[i].Manager = g_items + i; g_items[i].References = g_gifts[i].References = g_prices[i].References = 1;
            g_isGift[i] = Dice(3) != 0; At<long>(g_gifts + i, 0x28) = Dice(3); At<char>(g_gifts + i, 0x2C) = Dice(3) == 0; At<long>(g_prices + i, 0x28) = Dice(5) ? budget + Dice(budget > 1 ? budget : 3) - (budget > 1 ? budget / 2 : 1) : Dice(3000);
        }
        for (k = 0; k < SHOPS; ++k) {
            bool dead = Dice(8) == 0, open = Dice(6) != 0, hasShop = Dice(6) != 0, gone = Dice(8) == 0; g_noSim[k] = Dice(8) == 0; g_wares[k] = Dice(4);
            std::memset(g_buildings[k], 0x5A, 0x100); parts[1] = g_shops + k; Interface(g_buildings[k], maps[k], 2, shop, parts); if (!hasShop) g_buildings[k][0x2A] &= ~8; g_buildings[k][0x91] = dead ? 0xFF : 0xFE;
            std::memset(g_sim + k, 0, sizeof(Def)); g_sim[k].Table = table; g_sim[k].References = 1; At<long>(g_sim + k, 0x3C) = open ? 0xFF : 0xEF;
            { Node* h = g_headers + k; Node* n = g_nodes[k]; h->Up = 0; h->Left = h->Right = h; h->Colour = 0; for (i = 0; i < g_wares[k]; ++i) { g_ware[k][i] = i * 4 + Dice(4); n[i].Key = 50 + g_ware[k][i]; n[i].Value = 1; n[i].Left = n[i].Right = 0; }
              if (g_wares[k]) { i = g_wares[k] / 2; h->Up = n + i; n[i].Up = h; h->Left = n; h->Right = n + g_wares[k] - 1; if (i > 0) { n[i].Left = n; n[0].Up = n + i; } if (i + 1 < g_wares[k]) { n[i].Right = n + i + 1; n[i + 1].Up = n + i; } } }
            if (k < buildings) { link[k].Item = gone ? 0 : g_buildings[k]; link[k].Next = &header; link[k].Previous = header.Previous; header.Previous->Next = link + k; header.Previous = link + k; }
            if (k < buildings && !gone && !dead && !g_noSim[k] && open && hasShop) for (i = 0; i < g_wares[k]; ++i) {
                int w = g_ware[k][i]; long cost = At<long>(g_prices + w, 0x28); if (g_isGift[w] && (At<long>(g_gifts + w, 0x28) == 1 || At<char>(g_gifts + w, 0x2C))) continue;
                if (Abs(cost - budget) < Abs(budget - bestValue) && cost - budget < budget / 4) { bestValue = cost; best = 50 + w; }
            }
        }
        std::memcpy(was, g_self, sizeof(was)); if (member && !g_noVillage && best) { was[0x74 / 4] = best; was[0x70 / 4] = price - bestValue; ++gifts; }
        g_maps = g_mapsGone = g_deletes = 0; g_strings = g_stringsGone = 0;
        Row(g_self, 0);
        CHECK(std::memcmp(was, g_self, sizeof(was)) == 0); CHECK(g_maps == g_mapsGone && g_deletes == 0 && g_strings == g_stringsGone); CHECK(g_seed == (member && !g_noVillage ? seed : g_seed));
        for (i = 0; i < WARES; ++i) CHECK(g_items[i].References == 1 && g_gifts[i].References == 1 && g_prices[i].References == 1); for (k = 0; k < SHOPS; ++k) CHECK(g_sim[k].References == 1);
        if (g_bad > 20) break;
    }
    CHECK(gifts > 500);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006cf530_TEST PASS\n");
    return 0;
}
