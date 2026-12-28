// Behaviour test for 0x00789E60: CTCHeroRangedAttacks::IsAbleToUseRangedWeapon() -- whether the hero may fire
// All combinations of: abilities component none, free or locked; spell mode; action none, of another group, or of group 100 with priority 249 and 250; weapon none, dead, without its component, not for projectiles, or right; six modes. The answer, and how far the questions went.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* attacks);
#pragma comment(linker, "/alternatename:@Function@4=?IsAbleToUseRangedWeapon@CTCHeroRangedAttacks@@ABE_NXZ")
struct Pair { long Type; void* Component; }; static char g_thing[0xA0], g_attacks[0x20], g_creature[0x110], g_player[0x220], g_action[0x30], g_weapon[0xA0], g_abilities[0x10], g_carrying[4], g_weaponPart[4], g_manager[4], g_other[0x10]; static void* g_mode[1];
static void* g_inHand; static bool g_projectile; static long g_modeType;
static void Components(void* thing, Pair* pairs, int count) { for (int i = 0; i < count; ++i) At<unsigned long>(thing, 0x20 + pairs[i].Type / 32 * 4) |= 1ul << (pairs[i].Type % 32); At<Pair*>(thing, 0x44) = pairs; At<Pair*>(thing, 0x48) = pairs + count; At<Pair*>(thing, 0x4C) = pairs + count; }
extern "C" void* __fastcall PeekPlayer(void* thing) { Log("player"); CHECK(thing == g_thing); return g_player; }
extern "C" void* __fastcall GetThingInPrimarySlot(void* carrying) { Log("hand"); CHECK(carrying == g_carrying); return g_inHand; }
extern "C" bool __fastcall IsProjectileWeapon(void* weapon) { Log("weapon"); CHECK(weapon == g_weaponPart); return g_projectile; }
extern "C" void* __fastcall GetCurrentMode(void* manager) { Log("mode"); CHECK(manager == g_manager); return g_mode; }
static long __fastcall GetType(void* mode) { Log("type"); CHECK(mode == g_mode); return g_modeType; }
static void __fastcall Wrong(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:?PeekPlayer@CThing@@QBEABVCPlayer@@XZ=@PeekPlayer@4")
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@GetThingInPrimarySlot@4")
#pragma comment(linker, "/alternatename:?IsProjectileWeapon@CTCWeapon@@QBE_NXZ=@IsProjectileWeapon@4")
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=@GetCurrentMode@4")
int main()
{
    static const long modes[] = { 24, 25, 26, 69, 70, 71 }; void* table[3] = { (void*)Wrong, (void*)GetType, (void*)Wrong }; g_mode[0] = table; At<void*>(g_attacks, 4) = g_thing; At<void*>(g_attacks, 0xC) = g_creature;
    for (int ability = 0; ability < 3; ++ability) for (int spell = 0; spell < 2; ++spell) for (int act = 0; act < 5; ++act) for (int hand = 0; hand < 5; ++hand) for (int m = 0; m < 6; ++m) {
        Pair own[7] = { { 0x30, g_other }, { 0x31, g_manager }, { 0x44, g_other }, { 0x46, g_carrying }, { 0xA5, g_other }, { 0xA7, g_abilities } }, weapon[4] = { { 0x47, g_other }, { 0x48, g_weaponPart }, { 0x49, g_other } }; if (!ability) own[5].Type = 0xA6;
        memset(g_thing, 0, sizeof g_thing); memset(g_weapon, 0, sizeof g_weapon); Components(g_thing, own, 6); if (hand == 2) weapon[1].Type = 0x47; Components(g_weapon, weapon, 3);
        g_abilities[0xC] = ability == 2; g_other[0xC] = 1; g_player[0x218] = (char)spell; At<void*>(g_creature, 0x100) = act ? g_action : 0; At<long>(g_action, 0x20) = act == 1 ? 99 : act == 4 ? 101 : 100; At<long>(g_action, 0x24) = act == 2 ? 249 : 250;
        g_inHand = hand ? g_weapon : 0; g_weapon[0x91] = hand == 1 ? 3 : 2; g_projectile = hand == 4; g_modeType = modes[m];
        bool blocked = ability == 2, stopped = blocked || spell || act == 3, armed = !stopped && hand == 4, able = armed && (modes[m] == 25 || modes[m] == 70);
        CHECK(Function(g_attacks) == able); EXPECT(blocked ? "" : stopped ? "player " : hand < 3 ? "player hand " : !armed ? "player hand weapon " : "player hand weapon mode type ");
    }
    printf(g_fails ? "00789e60_TEST FAIL\n" : "00789e60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
