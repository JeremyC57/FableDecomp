// Behaviour test for 0x0065A852: CTCVillage::SetEnemyToHeroStatus()
// It links the row's own object. Expected from the code of Fable.exe: the enemy component (interface 49h) of the village's thing is looked up; when StanceToHero (+98h) is hostile, 1,
// the hero is added to its enemies if IS_THING_ALIVE says so; for every other stance the hero is taken out, alive or not.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_village[0x40], g_thing[0x40], g_manager[4], g_player[4], g_hero[4], g_enemy[8]; static bool g_alive;
extern "C" bool __fastcall Has(void* bits, void*, unsigned int index) { CHECK(bits == g_thing + 8 && index == 0x49); return true; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
extern "C" void* __fastcall Manager(void* village) { CHECK(village == g_village); return g_manager; }
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@Manager@4")
extern "C" void* __fastcall Player(void* manager) { CHECK(manager == g_manager); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Player@4")
extern "C" void* __fastcall Hero(void* player) { CHECK(player == g_player); return g_hero; }
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Hero@4")
// The linker takes no alias for a template, so this one is defined here under its own name.
class CThing; template<class T> bool __fastcall IS_THING_ALIVE(const T& thing);
template<> bool __fastcall IS_THING_ALIVE<const CThing*>(const CThing* const& thing) { CHECK((void*)thing == g_hero); strcat(g_log, "alive "); return g_alive; }
static void Say(const char* what, void* enemy, void* thing) { CHECK(thing == g_hero); char b[32]; sprintf(b, "%s%d ", what, (int)((int*)enemy - g_enemy)); strcat(g_log, b); }
extern "C" void __fastcall Add(void* enemy, void*, void* thing) { Say("add", enemy, thing); }
#pragma comment(linker, "/alternatename:?AddEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z=@Add@12")
extern "C" void __fastcall Remove(void* enemy, void*, void* thing) { Say("remove", enemy, thing); }
#pragma comment(linker, "/alternatename:?RemoveEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z=@Remove@12")
extern "C" void __fastcall Function(void* village);
#pragma comment(linker, "/alternatename:@Function@4=?SetEnemyToHeroStatus@CTCVillage@@AAEXXZ")
int main()
{
    // the components of the thing: pairs of interface and component, in order; the enemy component stands at each place once
    for (int count = 1; count < 7; ++count) for (int place = 0; place < count; ++place) for (int stance = -1; stance < 4; ++stance) for (int alive = 0; alive < 2; ++alive) {
        int pairs[8][2]; for (int i = 0; i < 8; ++i) { pairs[i][0] = 0x49 + 3 * (i - place); pairs[i][1] = (int)(g_enemy + i); }
        memset(g_village, 0x5A, sizeof g_village); memset(g_thing, 0x5A, sizeof g_thing); g_village[1] = (int)g_thing; g_village[0x26] = stance; g_thing[0x11] = (int)pairs[0]; g_thing[0x12] = (int)pairs[count]; g_thing[0x13] = (int)pairs[8];
        g_alive = alive != 0; char want[32]; strcpy(want, stance == 1 ? "alive " : ""); if (stance != 1 || alive) sprintf(want + strlen(want), "%s%d ", stance == 1 ? "add" : "remove", place);
        Function(g_village); CHECK(!strcmp(g_log, want)); g_log[0] = 0;
    }
    printf(g_fails ? "0065a852_TEST FAIL\n" : "0065a852_TEST PASS\n");
    return g_fails ? 1 : 0;
}
