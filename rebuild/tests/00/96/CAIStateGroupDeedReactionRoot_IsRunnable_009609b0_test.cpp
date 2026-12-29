// Links the row's object: CAIStateGroup_DeedReactionRoot::IsRunnable. A fresh opinion source (the one of the world, else the nearest one round the creature) gives a
// virtual deed; else the pending deed of the hero counts when the hero is always noticed or the creature perceives somebody, unless the deed stops while the
// creature follows. The engine is bound here (the search itself is this object's own copy, over one map of four cells); the test compares with a plain model.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[]; extern "C" void* ThingTable[];
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable || self->Table == ThingTable); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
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
struct Box { long Left, Top, Right, Bottom; }; struct Node { void* Who; Node* Next; };
struct Filter { Ptr Creature; long Source, Fill, Deed, DeedHigh; };
extern "C" bool __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?IsRunnable@CAIStateGroup_DeedReactionRoot@@UAE_NXZ")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsOpinionSourceWithFreshDeed@@QBE_NABVCThing@@@Z=@Fresh@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PlaceOf@8")
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@PlaceOf@8")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@MapsIn@16")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@Clip@20")
#pragma comment(linker, "/alternatename:?GetExtendedSightRadius@CTCPerceiveThing@@QBEMXZ=@Radius@8")
#pragma comment(linker, "/alternatename:?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ=@Perceived@8")
#pragma comment(linker, "/alternatename:?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ=@Aware@8")
#pragma comment(linker, "/alternatename:?GetHeadPendingDeed@CTCCreatureOpinionOfHero@@QAEPBVCOpinionDeed@@XZ=@HeadDeed@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@HeroOf@8")
#pragma comment(linker, "/alternatename:?IsFollower@CTCFollowed@@QBE_NPBVCThing@@@Z=@Follower@12")
#pragma comment(linker, "/alternatename:?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z=@RegionFollower@12")
#pragma comment(linker, "/alternatename:?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z=@EffectsOf@16")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_GameComponent")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_LayerInfo")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_Layers")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_Scanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_Search")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_Lookups")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@")
#pragma comment(linker, "/alternatename:_ThingTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
enum { THINGS = 4 }; static unsigned char g_things[THINGS][0x100], g_self[0x40]; static char g_perceive[0x40], g_opinion, g_logs[THINGS], g_followed, g_region, g_players, g_player; static long g_sources[THINGS][0x24]; static long g_maps0[THINGS][5][2];      // 0 the creature, 1 the hero
static void *g_world[32], *g_tools[8]; static unsigned char g_manager[0x720]; static bool g_fresh[THINGS], g_aware, g_follows, g_regionFollows, g_block, g_restrict; static int g_perceived, g_found, g_searches, g_asked; static float g_radius; static long g_box[4]; static void* g_heroNow; static long g_deed[8]; static bool g_hasDeed; static Def g_effects; static void* g_game[12];
extern "C" { void* GameComponent; long Layers = 1; extern const long LayerInfo[4] = { 0, 1, 0, 0 }; unsigned long Lookups, Scanned, Search; }
static void* g_oneMap; static long g_level[5]; static void* g_cells[3]; static Node* g_cell[4]; static Node g_nodes[THINGS]; static void* g_map[8]; static unsigned long g_who[THINGS][24];
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return g_world; }
extern "C" bool __fastcall Fresh(const Filter* self, int, void* thing) { int i = ((unsigned char*)thing - g_things[0]) / 0x100; CHECK(self->Creature.Table == PointerTable && self->Creature.Item == g_things[0] && self->Source == 33 && self->Deed == 11 && self->DeedHigh == 22 && i >= 0 && i < THINGS); ++g_asked; return g_fresh[i]; }
extern "C" const float* __fastcall PlaceOf(void* self, int) { return (float*)((char*)self + 0xA0); }
extern "C" void __fastcall MapsIn(void* self, int, const long* box, Vec* maps) { int i; CHECK(self == g_tools && (void*)maps == g_tools + 3); for (i = 0; i < 4; ++i) CHECK(box[i] == g_box[i]); ++g_searches; g_oneMap = g_map; maps->first = (char*)&g_oneMap; maps->last = maps->end = (char*)(&g_oneMap + 1); }
extern "C" Box* __fastcall Clip(void* self, int, Box* result, const void* map, const Box* area) { CHECK(self == g_tools && map == g_map && area->Left == g_box[0]); result->Left = 0; result->Top = 0; result->Right = 3; result->Bottom = 4; return result; }
extern "C" float __fastcall Radius(void* self, int) { CHECK(self == g_perceive); return g_radius; }
extern "C" void* __fastcall Perceived(void* self, int) { CHECK(self == g_perceive); return g_perceived ? g_things[g_perceived] : 0; }
extern "C" bool __fastcall Aware(void* self, int) { CHECK(self == g_perceive); return g_aware; }
extern "C" long* __fastcall HeadDeed(void* self, int) { CHECK(self == &g_opinion); return g_hasDeed ? g_deed : 0; }
extern "C" void* __fastcall MainPlayer(void* self, int) { CHECK(self == &g_players); return &g_player; }
extern "C" void* __fastcall HeroOf(void* self, int) { CHECK(self == &g_player); return g_heroNow; }
extern "C" bool __fastcall Follower(void* self, int, void* thing) { CHECK(self == &g_followed && thing == g_things[0]); return g_follows; }
extern "C" bool __fastcall RegionFollower(void* self, int, void* thing) { CHECK(self == &g_region && thing == g_things[0]); return g_regionFollows; }
extern "C" Def** __fastcall EffectsOf(char* self, int, Def** result, long type) { CHECK(self >= g_logs && self < g_logs + THINGS && type == 77); ++g_effects.References; *result = &g_effects; return result; }
static unsigned long g_dice = 99; static int Dice(int n) { g_dice = g_dice * 1664525 + 1013904223; return (int)((g_dice >> 8) % n); }
int main()
{
    static const long types[3][3] = { { 0x34, 0x4F, 0x50 }, { 0x50, 0x51, 0x7A }, { 0x40, 0x50, 0x51 } }; static const float radii[4] = { 15.2f, 16, 7.01f, 0 }; static const long ceilings[4] = { 16, 16, 8, 0 };
    void *table[4], *brain[8]; int c, i, k, virtuals = 0, reals = 0, searched = 0; for (i = 0; i < 4; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; for (i = 0; i < 8; ++i) brain[i] = 0; brain[6] = g_things[0];
    GameComponent = g_game; g_game[7] = &g_players; g_world[0x74 / 4] = g_manager; g_world[8] = g_tools; g_map[1] = g_level; g_level[1] = 2; g_map[5] = g_cells; g_cells[0] = g_cell; for (i = 0; i < THINGS; ++i) { g_who[i][1] = (unsigned long)g_things[i]; g_nodes[i].Who = g_who[i]; }
    for (c = 0; c < 40000; ++c) {
        int only = Dice(5) - 1, r = Dice(4), best = -1, thing, react = -1, heroKind = Dice(6); bool perceives = Dice(4) != 0, opinion = Dice(5) != 0, heroSource = Dice(2) != 0, always = Dice(2) != 0, logs[THINGS], followed = Dice(2) != 0, region = Dice(2) != 0, fov = Dice(4) != 0, result = false, isVirtual = false, alive, held = Dice(2) != 0; unsigned char was[0x40]; float nearest = 1e9f;
        std::memset(g_things, 0x5A, sizeof(g_things)); std::memset(g_self, 0x5A, sizeof(g_self)); At<void*>(g_self, 4) = brain; At<long>(g_self, 0x28) = 11; At<long>(g_self, 0x2C) = 22; At<long>(g_self, 0x30) = 33; At<void*>(g_self, 0x14) = ThingTable; At<void*>(g_self, 0x18) = 0;
        for (i = 0; i < THINGS; ++i) {
            void* parts[5]; long kinds[5]; int n = 0; logs[i] = i > 0 && Dice(3) != 0; g_fresh[i] = Dice(4) == 0; g_things[i][0x91] = 0x5A; for (k = 0; k < 0x24; ++k) g_sources[i][k] = 1000 * i + k; At<char>(g_sources[i], 0x75) = i == 1 && always;
            if (i == 0) { kinds[n] = 0x34; parts[n++] = g_perceive; kinds[n] = 0x4F; parts[n++] = &g_opinion; } kinds[n] = 0x50; parts[n++] = g_sources[i]; if (i) { kinds[n] = 0x51; parts[n++] = g_logs + i; } if (i == 1) { kinds[n] = 0x7A; parts[n++] = &g_region; kinds[n] = 0xBC; parts[n++] = &g_followed; }
            Interface(g_things[i], g_maps0[i], n, kinds, parts); if (!logs[i]) g_things[i][0x2A] &= ~2; At<float>(g_things[i], 0xA0) = 100.75f + 3 * i; At<float>(g_things[i], 0xA4) = -20.25f + (i == 2 ? -1.5f : 0); At<float>(g_things[i], 0xA8) = i == 3 ? -9.0f + Dice(18) : 0; g_who[i][0x13] = Search;
        }
        if (!perceives) g_things[0][0x26] &= ~0x10; if (!opinion) g_things[0][0x29] &= ~0x80; if (!region) g_things[1][0x2F] &= ~4; if (!followed) g_things[1][0x37] &= ~0x10; if (!heroSource && only != 1) { g_things[1][0x2A] &= ~1; g_fresh[1] = false; } else heroSource = true;
        g_things[1][0x91] = heroKind == 1 ? 0x5B : 0x5A; g_heroNow = heroKind == 0 ? 0 : g_things[1]; alive = heroKind > 1; g_perceive[0x2F] = fov; g_perceived = Dice(4); g_aware = Dice(4) != 0; g_radius = radii[r]; At<void*>(g_manager, 0x714) = 0; At<void*>(g_manager, 0x718) = only < 0 ? 0 : g_things[only];
        for (i = 0; i < 4; ++i) g_cell[i] = 0; for (i = 0; i < THINGS; ++i) if (Dice(2)) { int at = Dice(4); g_nodes[i].Next = g_cell[at]; g_cell[at] = g_nodes + i; if (g_fresh[i]) { float x = At<float>(g_things[i], 0xA0) - 100.75f, y = At<float>(g_things[i], 0xA4) + 20.25f, z = At<float>(g_things[i], 0xA8), d = x * x + y * y + z * z; if (d < nearest) { nearest = d; best = i; } else if (d == nearest) { g_cell[at] = g_nodes[i].Next; } } }
        k = perceives ? ceilings[r] : 15; g_box[0] = 100 - k; g_box[1] = -20 - k; g_box[2] = 100 + k; g_box[3] = -20 + k; g_hasDeed = Dice(5) != 0; g_deed[0] = 77; g_deed[1] = 88; g_deed[6] = 0; i = Dice(3); g_deed[7] = i ? (long)g_things[i - 1] : 0; g_follows = Dice(3) == 0; g_regionFollows = Dice(3) == 0; g_block = Dice(2) != 0; g_restrict = Dice(2) != 0;
        std::memset(&g_effects, 0, sizeof(Def)); g_effects.Table = table; g_effects.References = held; At<unsigned char>(&g_effects, 0x7C) = g_restrict ? 0x02 : 0xFD; At<unsigned char>(&g_effects, 0x7D) = g_block ? 0x04 : 0xFB; std::memcpy(was, g_self, sizeof(was));
        // the model
        thing = only; if (only < 0 || !g_fresh[only]) { thing = best; ++searched; }
        if (thing > 0) { react = thing; isVirtual = result = true; }
        else if (opinion && g_hasDeed) {
            bool stopped = alive && logs[1] && g_block && ((followed && g_follows) || (region && g_regionFollows));
            if (!stopped) { if (alive && heroSource && always) react = 1; else if (perceives && g_perceived && g_aware && fov) react = g_perceived; if (react >= 0) result = logs[react] && (!g_restrict || (void*)g_deed[7] == g_things[0]); }
        }
        if (react >= 0) At<void*>(was, 0x18) = g_things[react];
        if (result) { At<bool>(was, 0x24) = isVirtual; At<long>(was, 0x1C) = isVirtual ? g_sources[react][0x20] : 77; At<long>(was, 0x20) = isVirtual ? g_sources[react][0x21] : 88; if (isVirtual) ++virtuals; else ++reals; }
        g_made = g_gone = g_set = g_deletes = 0; g_searches = g_asked = 0; i = Search;
        CHECK(Row(g_self, 0) == result); CHECK(std::memcmp(was, g_self, sizeof(was)) == 0); CHECK(g_searches == (only < 0 || !g_fresh[only]) && Search == (unsigned long)(i + g_searches) && g_made == g_gone && g_effects.References == held && (!held || g_deletes == 0));
        if (g_bad > 20) break;
    }
    CHECK(virtuals > 1000 && reals > 1000 && searched > 1000);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009609b0_TEST PASS\n");
    return 0;
}
