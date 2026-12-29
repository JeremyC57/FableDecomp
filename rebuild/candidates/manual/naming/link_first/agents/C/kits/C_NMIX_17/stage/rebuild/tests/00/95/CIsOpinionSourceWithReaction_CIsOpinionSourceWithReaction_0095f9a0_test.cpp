// Behaviour test for 0x0095F9A0: CIsOpinionSourceWithReaction::CIsOpinionSourceWithReaction(group) -- remembers the state group and the reaction manager, and works out two flags about the player and the creature's opinion
// Every mix of: a player, his creature, his two follower components and what they answer, the creature's sight component, what it sees, for how long, its flag, the opinion component; the components in their maps between neighbours and behind the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void* __fastcall Function(void* self, void* edx, void* group);
#pragma comment(linker, "/alternatename:@Function@12=??0CIsOpinionSourceWithReaction@@QAE@PAVCAIStateGroup_OpinionReactionRoot@@@Z")
extern "C" { char* g_gamePointer; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
static char g_game[0x40], g_world[0x80], g_manager[4], g_group[8], g_brain[0x20], g_creature[0x60], g_hero[0x60], g_player[4], g_other[4], g_sight[0x40], g_parts[4]; static long g_heroMap[14], g_creatureMap[14]; static bool g_hasPlayer, g_follows, g_region; static void *g_heroPointer, *g_seen; static int g_follow, g_regions;
extern "C" void* __fastcall GetWorld(const void* group) { CHECK(group == g_group); return g_world; }
extern "C" const void* __fastcall PeekPlayer(const void* world) { CHECK(world == g_world); return g_hasPlayer ? g_player : 0; }
extern "C" void* __fastcall GetControlled(const void* player) { CHECK(player == g_player); return g_heroPointer; }
extern "C" bool __fastcall IsFollower(const void* followed, void*, const void* thing) { CHECK(followed == g_parts && thing == g_creature); ++g_follow; return g_follows; }
extern "C" bool __fastcall IsRegionFollower(const void* follower, void*, const void* thing) { CHECK(follower == g_parts + 1 && thing == g_creature); ++g_regions; return g_region; }
extern "C" const void* __fastcall GetPerceived(const void* sight) { CHECK(sight == g_sight); return g_seen; }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@PeekPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetControlled@4")
#pragma comment(linker, "/alternatename:?IsFollower@CTCFollowed@@QBE_NPBVCThing@@@Z=@IsFollower@12")
#pragma comment(linker, "/alternatename:?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z=@IsRegionFollower@12")
#pragma comment(linker, "/alternatename:?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ=@GetPerceived@4")
static char g_decoy[0x60];
// the map of a thing: the entries of its parts between neighbours one type below and one above; the part `lost` (1, 2) has its bit, but lies behind the end: the function takes the word behind the last entry
static void Set(char* thing, long* map, int type1, bool has1, void* part1, int type2, bool has2, void* part2, int lost)
{
    memset(thing, 0, 0x60); long* e = map; const int types[2] = { type1, type2 }; const bool has[2] = { has1, has2 }; void* const parts[2] = { part1, part2 };
    for (int i = 0; i < 2; ++i) { *e++ = types[i] - 1; *e++ = (long)g_decoy; if (has[i]) { At<unsigned long>(thing, 0x20 + (types[i] >> 5) * 4) |= 1UL << (types[i] & 31); if (lost != i + 1) { *e++ = types[i]; *e++ = (long)parts[i]; } } *e++ = types[i] + 1; *e++ = (long)g_decoy; }
    e[0] = 0; e[1] = lost && has[lost - 1] ? (long)parts[lost - 1] : (long)g_decoy; At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = e;
}
int main()
{
    g_gamePointer = g_game; At<void*>(g_game, 0x24) = g_world; At<void*>(g_world, 0x74) = g_manager; At<void*>(g_group, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature;
    for (int n = 0; n < 3 * 4096; ++n) {
        int k = n % 4096, lost = n / 4096; g_hasPlayer = k & 1; g_heroPointer = k & 2 ? g_hero : 0; bool followed = (k & 4) != 0, regional = (k & 8) != 0; g_follows = (k & 16) != 0; g_region = (k & 32) != 0; bool sees = (k & 64) != 0, opinion = (k & 128) != 0; void* hero = g_hasPlayer ? g_heroPointer : 0; g_seen = k & 256 ? hero : g_other; float timer = k & 512 ? 0.5f : k & 1024 ? -0.5f : 0.0f; bool ignore = (k & 2048) != 0;
        Set(g_hero, g_heroMap, 0x7A, regional, g_parts + 1, 0xBC, followed, g_parts, lost); Set(g_creature, g_creatureMap, 0x34, sees, g_sight, 0x4F, opinion, g_parts + 2, lost); memset(g_sight, 0, sizeof g_sight); At<float>(g_sight, 0x18) = timer; g_sight[0x2F] = ignore; g_follow = g_regions = 0;
        char self[0x18]; memset(self, 0x5A, sizeof self); CHECK((FillStack(), Function)(self, 0, g_group) == self); bool a = hero && followed && g_follows, b = hero && regional && g_region;
        CHECK(At<void*>(self, 0) == g_group && At<void*>(self, 4) == (opinion ? g_parts + 2 : 0) && At<void*>(self, 8) == g_manager && self[0xC] == (a || b) && self[0xD] == (sees && g_seen == hero && timer != 0 && ignore) && self[0xE] == 0x5A && self[0x14] == 0x5A); CHECK(g_follow == (hero && followed) && g_regions == (hero && regional && !a));
    }
    printf(g_fails ? "0095f9a0_TEST FAIL\n" : "0095f9a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
