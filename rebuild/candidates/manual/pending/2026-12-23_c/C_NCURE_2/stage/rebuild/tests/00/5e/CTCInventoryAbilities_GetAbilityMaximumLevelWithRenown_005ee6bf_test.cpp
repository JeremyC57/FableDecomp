// Behaviour test for 0x005EE6BF CTCInventoryAbilities::GetAbilityMaximumLevelWithRenown, linked with the row's object: one level less for a good hero (above 0.33) with an evil ability (cost factor below zero) and for
// an evil hero (below 0.66) with a good ability; the hero's stats are component 4.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5b, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static SComponent g_near[32][24]; static int g_nearAt; static char g_wrong[0x400];                           // the map gets neighbours of each entry that the thing has no bit for
static void Give(char* thing, long type, const SComponent* map, int count)
{
    thing[0x20 + type / 8] |= 1 << (type & 7); SComponent* out = g_near[g_nearAt++ & 31]; int n = 0;
    for (int i = 0; i < count; ++i) { if (!n || out[n - 1].Type < map[i].Type - 1) { out[n].Type = map[i].Type - 1; out[n++].Component = g_wrong; } if (n && out[n - 1].Type == map[i].Type) --n; out[n++] = map[i]; out[n].Type = map[i].Type + 1; out[n++].Component = g_wrong; }
    out[n].Type = 0x7fffffff; out[n].Component = g_wrong; Put(thing, 0x44, out); Put(thing, 0x48, out + n);
}
extern "C" { float g_zero = 0.001f; }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_zero")
static char g_owner[0x10], g_stats[4]; static float g_morality, g_factor; static void* g_asked;
extern "C" long __fastcall MaximumLevel(const void* self, int, long ability) { Word(self == g_owner && ability == 17 ? "" : "level?; "); return 40; }
#pragma comment(linker, "/alternatename:?GetAbilityMaximumLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z=@MaximumLevel@12")
extern "C" float __fastcall Morality(const void* stats) { g_asked = (void*)stats; return g_morality; }
#pragma comment(linker, "/alternatename:?GetMoralityPercentage@CTCHeroStats@@QBEMXZ=@Morality@4")
extern "C" float __fastcall CostFactor(void* self, int, long ability) { Word(self == g_owner && ability == 17 ? "" : "factor?; "); return g_factor; }
#pragma comment(linker, "/alternatename:?GetAbilityMoralityCostFactor@CTCInventoryAbilities@@QAEMW4EHeroAbility@@@Z=@CostFactor@12")
extern "C" long __fastcall Level(void* self, int, long ability);
#pragma comment(linker, "/alternatename:@Level@12=?GetAbilityMaximumLevelWithRenown@CTCInventoryAbilities@@QAEJW4EHeroAbility@@@Z")

int main()
{
    static SComponent map[2] = { { 4, g_stats }, { 0x7fffffff, 0 } }; Give(g_thing, 4, map, 1); Put(g_owner, 4, (void*)g_thing);
    static const struct { float Morality, Factor; long Want; } cases[14] = { { 0.5f, -1.0f, 39 }, { 0.34f, -0.0011f, 39 }, { 0.32f, -1.0f, 40 }, { 0.5f, -0.0009f, 40 }, { 0.5f, 0.0f, 40 }, { 0.5f, 0.0009f, 40 }, { 0.5f, 0.0011f, 39 },
        { 0.65f, 1.0f, 39 }, { 0.67f, 1.0f, 40 }, { 0.0f, 1.0f, 39 }, { 1.0f, -1.0f, 39 }, { 0.67f, -0.0011f, 39 }, { 0.1f, 0.0009f, 40 }, { 0.5f, -0.001f, 40 } };
    for (int i = 0; i < 14; ++i) { g_morality = cases[i].Morality; g_factor = cases[i].Factor; g_asked = 0; Dirty(); CHECK(Level(g_owner, 0, 17) == cases[i].Want && g_asked == (void*)g_stats && !g_words[0]); }
    memset(g_thing + 0x20, 0, 0x24); g_asked = g_stats; g_morality = 0.5f; g_factor = 1.0f; Dirty(); CHECK(Level(g_owner, 0, 17) == 39 && g_asked == 0);   // without stats the question goes to a null pointer
    puts("005ee6bf_TEST PASS");
    return 0;
}
