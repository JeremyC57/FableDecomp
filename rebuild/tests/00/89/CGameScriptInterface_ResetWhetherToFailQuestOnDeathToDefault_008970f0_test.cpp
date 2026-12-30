// Behaviour test for 0x008970F0: CGameScriptInterface::ResetWhetherToFailQuestOnDeathToDefault() const -- resets the rule for the quest in the hero statistics (component 4) of the live hero
// Without a hero, with a dead one or without the component nothing happens; components with numbers just below and above stand in the map.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ResetWhetherToFailQuestOnDeathToDefault@CGameScriptInterface@@UBEXXZ")
struct Entry { long type; void* component; };
static void SetMap(unsigned char* thing, Entry* entry, int count) { At<Entry*>(thing, 0x44) = entry; At<Entry*>(thing, 0x48) = entry + count; At<Entry*>(thing, 0x4C) = entry + count; memset(thing + 0x50, 0, 4); }
static void SetBit(unsigned char* thing, int type, bool on) { unsigned char mask = (unsigned char)(1 << (type & 7)); if (on) thing[0x20 + type / 8] |= mask; else thing[0x20 + type / 8] &= ~mask; }
static unsigned char g_script[0x20], g_hero[0xA0]; static long g_manager, g_player, g_stats[4]; static void* g_controlled;
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_manager); Log("main"); return &g_player; }
extern "C" void* __fastcall Controlled(const void* self) { CHECK(self == &g_player); Log("hero"); return g_controlled; }
extern "C" void __fastcall Reset(void* self) { CHECK(self == &g_stats[1]); Log("reset"); }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?ResetWhetherToFailQuestOnDeathToDefault@CTCHeroStats@@QAEXXZ=@Reset@4")
int main()
{
    char* const level = Here();
    Entry entry[3] = { { 3, &g_stats[0] }, { 4, &g_stats[1] }, { 5, &g_stats[2] } }; At<void*>(g_script, 0x14) = &g_manager;
    for (int who = 0; who < 2; ++who) for (int dead = 0; dead < 2; ++dead) for (int has = 0; has < 2; ++has) for (int other = 0; other < 256; other += 255) {
        memset(g_hero, other, sizeof g_hero); g_hero[0x91] = (unsigned char)((other & 0xFE) | dead); SetBit(g_hero, 4, has != 0); SetMap(g_hero, entry, 3); g_controlled = who ? g_hero : 0;
        Dirty(); Function(g_script); EXPECT(who && !dead && has ? "main hero reset " : "main hero "); }
    CHECK(Here() == level);
    printf(g_fails ? "008970f0_TEST FAIL\n" : "CGameScriptInterface_008970f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
