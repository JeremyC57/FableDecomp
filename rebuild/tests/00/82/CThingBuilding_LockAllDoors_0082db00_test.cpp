// Links the row's object: CThingBuilding::LockAllDoors. Every living door of the building (component 0x21) that its owner can lock is closed or opened by ScriptTriggerOpen; a jammed door stays as it is while the hero
// is near it or in the building, and a door that shall close at once stays open while the player stands in its way.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Row(void* self, int, bool lock, bool immediately);
#pragma comment(linker, "/alternatename:@Row@16=?LockAllDoors@CThingBuilding@@QAEX_N0@Z")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component, int slot = 0)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    static long maps[4][5][2]; long (*g_map)[2] = maps[slot]; int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" const float* __fastcall Pos(const void* self) { return &At<float>(self, 0xE0); }       // the places of the things of this test stand at +0xE0
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
static void Place(char* thing, float x, float y, float z) { At<float>(thing, 0xE0) = x; At<float>(thing, 0xE4) = y; At<float>(thing, 0xE8) = z; }
static bool Near(const float* p, float x, float y, float z) { double a = p[0] - x, b = p[1] - y, c = p[2] - z; bool near_by = a * a + b * b + c * c < 1e-6; if (!near_by) std::printf("(%g %g %g)\n", p[0], p[1], p[2]); return near_by; }
struct Node { Node *next, *prev; void* table; void* item; };
static Node g_end, g_nodes[3]; static char g_owner[0x20], g_tracker[0x20], g_navigation[4], g_players[4], g_player[4], g_hero[0x110], g_dead[0x110]; static long g_door[4];
static int g_situation; static bool g_noHero; static long g_doorMap[7][2];
extern "C" { float Radius = 25.0f; }
#pragma comment(linker, "/alternatename:?G_DoorPlayerRadiusSq@@3MB=_Radius")
extern "C" bool __fastcall Lockable(const void* self) { CHECK(self == g_door); return !(g_situation & 1); }
#pragma comment(linker, "/alternatename:?IsLockableByOwner@CTCDoor@@QBE_NXZ=@Lockable@4")
extern "C" bool __fastcall Closed(const void* self) { CHECK(self == g_door); return (g_situation & 2) != 0; }
#pragma comment(linker, "/alternatename:?IsClosed@CTCDoor@@QBE_NXZ=@Closed@4")
extern "C" void __fastcall Open(void* self, int, bool open) { CHECK(self == g_door); Log(open ? "open" : "close"); }
#pragma comment(linker, "/alternatename:?ScriptTriggerOpen@CTCDoor@@QAEX_N@Z=@Open@12")
extern "C" bool __fastcall Blocks(void* self, int, const float* pos) { CHECK(self == g_navigation && pos == &At<float>(g_hero, 0xE0)); return (g_situation & 4) != 0; }
#pragma comment(linker, "/alternatename:?WouldBlockPos@CTCSwitchableNavigation@@QAE_NABVC3DVector@@@Z=@Blocks@12")
extern "C" void* __fastcall Players(void* self) { CHECK(self == g_self); return g_players; }
#pragma comment(linker, "/alternatename:?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ=@Players@4")
extern "C" void* __fastcall PeekPlayers(const void* self) { CHECK(self == g_self); return g_players; }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CThing@@IBEABVCPlayerManager@@XZ=@PeekPlayers@4")
extern "C" void* __fastcall Main(void* self) { CHECK(self == g_players); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Main@4")
extern "C" void* __fastcall PeekMain(const void* self) { CHECK(self == g_players); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@PeekMain@4")
extern "C" void* __fastcall Hero(const void* self) { CHECK(self == g_player); return g_hero; }
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Hero@4")
extern "C" void* __fastcall PeekHero(const void* self) { CHECK(self == g_player); return g_noHero ? 0 : g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@PeekHero@4")
static void Set(int situation, float distance, void* inside, bool jammed)    // situation: 1 not lockable, 2 closed, 4 in the way
{
    int i; Clear(); g_situation = situation; g_noHero = false; std::memset(g_hero, 0, sizeof g_hero); std::memset(g_dead, 0, sizeof g_dead); g_dead[0x91] = 1; At<char>(g_hero, 0x91) = ~1; At<char>(g_other, 0x91) = ~1;
    Component(g_self, 0x21, g_owner); At<void*>(g_owner, 0xC) = &g_end;
    for (i = 0; i < 3; ++i) { g_nodes[i].next = i < 2 ? &g_nodes[i + 1] : &g_end; g_nodes[i].prev = i ? &g_nodes[i - 1] : &g_end; } g_end.next = &g_nodes[0]; g_end.prev = &g_nodes[2]; g_nodes[0].item = 0; g_nodes[1].item = g_dead; g_nodes[2].item = g_other;
    At<unsigned long>(g_other, 0x24) = 0x40; At<unsigned long>(g_other, 0x2C) = 0x2000000;            // the door has the components 0x26 and 0x79
    for (i = 0; i < 6; ++i) { static const long types[6] = { 0x25, 0x26, 0x27, 0x78, 0x79, 0x7A }; g_doorMap[i][0] = types[i]; g_doorMap[i][1] = (long)(i == 1 ? (char*)g_door : i == 4 ? g_navigation : (char*)g_table); } At<void*>(g_other, 0x44) = g_doorMap; At<void*>(g_other, 0x48) = g_doorMap + 6; At<void*>(g_other, 0x4C) = g_doorMap + 6;
    g_door[3] = jammed ? 5 : 0; Component(g_hero, 0x75, g_tracker, 1); At<void*>(g_tracker, 0x10) = inside; Place(g_other, 1, 2, 3); Place(g_hero, 1 + distance, 2, 3);
}
#define RUN(lock, now, expected, jam) Row(g_self, 0, lock, now); EXPECT(expected); CHECK(g_door[3] == (jam))
int main()
{
    int now;
    for (now = 0; now < 2; ++now) {
        Set(0, 100, 0, false); RUN(false, now, "open ", 0); Set(0, 100, 0, true); RUN(false, now, "open ", 5); Set(4, 0, g_self, true); RUN(false, now, "open ", 5);
        Set(0, 100, 0, false); RUN(true, now, "close ", 0); Set(2, 100, 0, false); RUN(true, now, "close ", 0); Set(6, 100, 0, false); RUN(true, now, "close ", 0);
        Set(1, 100, 0, false); RUN(true, now, "", 0); Set(1, 100, 0, false); RUN(false, now, "", 0);
        Set(4, 100, 0, false); RUN(true, now, now ? "" : "close ", 0); At<unsigned long>(g_other, 0x2C) = ~0x2000000ul; RUN(true, now, "close ", 0);
        Set(0, 4.9f, 0, true); RUN(true, now, "", 5); Set(0, -4.9f, 0, true); RUN(true, now, "", 5); Set(0, 5.0f, 0, true); RUN(true, now, "close ", 0); Set(0, 4.9f, 0, false); RUN(true, now, "close ", 0);
        Set(0, 0, 0, true); Place(g_hero, 1, 6.9f, 3); RUN(true, now, "", 5); Place(g_hero, 1, 2, 7.9f); RUN(true, now, "", 5); Place(g_hero, 4, 5, 6); RUN(true, now, "close ", 0);
        Set(0, 100, g_self, true); RUN(true, now, "", 5); Component(g_hero, 0x75, 0, 1); RUN(true, now, "close ", 0); Set(0, 100, g_other, true); RUN(true, now, "close ", 0);
        Set(0, 0, g_self, true); g_noHero = true; RUN(true, now, "close ", 5); Set(0, 0, g_self, true); At<char>(g_hero, 0x91) = 1; RUN(true, now, "close ", 5);
        Set(0, 100, 0, false); At<unsigned long>(g_other, 0x24) = ~0x40ul; RUN(true, now, "", 0); Set(0, 100, 0, false); g_nodes[1].item = g_other; RUN(true, now, "close close ", 0);
        Set(0, 100, 0, false); g_end.next = &g_end; RUN(true, now, "", 0); Set(0, 100, 0, false); Component(g_self, 0x21, 0); RUN(true, now, "", 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0082db00_TEST PASS\n");
    return 0;
}
