// Behaviour test for 0x008977F0: CGameScriptInterface::ApplyHeroPenaltyForDeath() const -- the penalty for the stats (kind 4) and the experience (kind 0x68) of the living hero
// No hero, a dead hero, a hero with either, both or none of the two components.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned char g_thing[0x100]; static long g_map[8][2]; static char g_part[8];                    // the map of components at +0x44: kind and component, in the order of the kinds
static void Components(int count, const long* kinds) { memset(g_thing, 0, sizeof g_thing); for (int i = 0; i < count; ++i) { g_map[i][0] = kinds[i]; g_map[i][1] = (long)&g_part[i]; At<unsigned long>(g_thing, 0x20 + (kinds[i] >> 5) * 4) |= 1UL << (kinds[i] & 31); } At<void*>(g_thing, 0x44) = g_map; At<void*>(g_thing, 0x48) = g_map + count; At<void*>(g_thing, 0x4C) = g_map + 8; At<bool>(g_thing, 0x50) = true; }
static void Behind(long kind, int count) { At<unsigned long>(g_thing, 0x20 + (kind >> 5) * 4) |= 1UL << (kind & 31); g_map[count][0] = kind; g_map[count][1] = (long)&g_part[count]; }      // the flag without a component: the code then takes the entry behind the last
static void OthersToo(long kind, long kind2) { memset(g_thing + 0x20, 0xFF, 36); At<unsigned long>(g_thing, 0x20 + (kind >> 5) * 4) &= ~(1UL << (kind & 31)); At<unsigned long>(g_thing, 0x20 + (kind2 >> 5) * 4) &= ~(1UL << (kind2 & 31)); }      // the flags of all kinds but these two
static int PartOf(const void* p) { return (int)((const char*)p - g_part); }

extern "C" void __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ApplyHeroPenaltyForDeath@CGameScriptInterface@@UBEXXZ")
static char g_manager, g_player; static bool g_hero;
extern "C" void* __fastcall Player(void* self) { CHECK(self == &g_manager); Log("player"); return &g_player; }
extern "C" void* __fastcall Creature(const void* self) { CHECK(self == &g_player); return g_hero ? g_thing : 0; }
extern "C" void __fastcall Stats(void* self) { CHECK(g_map[PartOf(self)][0] == 4); Log("stats"); }
extern "C" void __fastcall Experience(void* self) { CHECK(g_map[PartOf(self)][0] == 0x68); Log("experience"); }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Player@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Creature@4")
#pragma comment(linker, "/alternatename:?ApplyPenaltyForDeath@CTCHeroStats@@QAEXXZ=@Stats@4")
#pragma comment(linker, "/alternatename:?ApplyPenaltyForDeath@CTCHeroExperience@@QAEXXZ=@Experience@4")
int main()
{
    void* interface_[8]; memset(interface_, 0, sizeof interface_); interface_[5] = &g_manager;
    static const long sets[4][5] = { { 1, 3, 5, 0x67, 0x69 }, { 1, 4, 5, 0x67, 0x69 }, { 1, 3, 5, 0x68, 0x69 }, { 3, 4, 5, 0x68, 0x69 } }; static const char* want[4] = { "player ", "player stats ", "player experience ", "player stats experience " };
    for (int set = 0; set < 4; ++set) for (int flags = 0; flags < 256; ++flags) { Components(5, sets[set]); g_thing[0x91] = (unsigned char)flags; g_hero = true; Function(interface_); EXPECT(flags & 1 ? "player " : want[set]); }
    static const long neither[] = { 1, 3, 5, 0x67, 0x69 }; g_hero = true; Components(5, neither); Behind(4, 5); Function(interface_); EXPECT("player stats "); Components(5, neither); Behind(0x68, 5); Function(interface_); EXPECT("player experience "); Components(5, neither); OthersToo(4, 0x68); Function(interface_); EXPECT("player ");
    g_hero = false; Function(interface_); EXPECT("player ");
    printf(g_fails ? "008977f0_TEST FAIL\n" : "008977f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
