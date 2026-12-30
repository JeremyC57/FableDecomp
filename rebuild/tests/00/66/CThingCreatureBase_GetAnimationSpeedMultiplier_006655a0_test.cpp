// Links the row's object: CThingCreatureBase::GetAnimationSpeedMultiplier with every reason for another speed, alone and together. The expected speed is worked out from the game's rules in Want: turning by an animation, haste (twice), the hero's strike speed with its limits and the weapon's speed, bullet time (divided twice), and the root of it all.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
#include <cmath>
extern "C" float __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetAnimationSpeedMultiplier@CThingCreatureBase@@QBEMXZ")
struct Pair { long Id; void* Tc; };
struct Thing { char Data[0x240]; Pair Map[12]; };                    // the parts of CThing the row reads: the component bits (+0x20) and the sorted component map (+0x44)
static void Init(Thing& t) { std::memset(&t, 0, sizeof t); At<Pair*>(&t, 0x44) = At<Pair*>(&t, 0x48) = t.Map; At<Pair*>(&t, 0x4C) = t.Map + 12; }
static void Give(Thing& t, long id, void* tc)
{
    Pair* p = At<Pair*>(&t, 0x48); for (; p > t.Map && p[-1].Id > id; --p) *p = p[-1];
    p->Id = id; p->Tc = tc; ++At<Pair*>(&t, 0x48); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32;
}
static void Hole(Thing& t, long id, void* next, void* behind)        // the bit of id is set, the map has only id + 1: the search ends behind the last pair
{ Give(t, id + 1, next); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32; At<Pair*>(&t, 0x48)->Tc = behind; }
static Thing g_self, g_weapon; static long g_look, g_haste, g_experience, g_carrying, g_weaponTC, g_wrong; static char g_action[0x80], g_world[0x80], g_bullet[0x20]; static void* g_actionTable[40]; static void* g_slot;
static bool g_strike, g_hasted, g_stats, g_turning, g_affected; static float g_turn, g_hasteSpeed, g_speed, g_low, g_high, g_value, g_slow;
static bool __fastcall IsStrike(const void* self) { CHECK(self == g_action); return g_strike; }
static bool __fastcall ByHaste(const void* self) { CHECK(self == g_action); return g_hasted; }
static bool __fastcall ByStats(const void* self) { CHECK(self == g_action); return g_stats; }
#pragma comment(linker, "/alternatename:?IsCurrentlyTurningViaAnimation@CTCLook@@QBE_NXZ=@Turning@4")
extern "C" bool __fastcall Turning(const void* self) { CHECK(self == &g_look); return g_turning; }
#pragma comment(linker, "/alternatename:?GetAnimationTurningSpeedMultiplier@CTCLook@@QBEMXZ=@Turn@4")
extern "C" float __fastcall Turn(const void* self) { CHECK(self == &g_look); return g_turn; }
#pragma comment(linker, "/alternatename:?GetActionSpeedMultiplier@CTCHaste@@QBEMXZ=@Haste@4")
extern "C" float __fastcall Haste(const void* self) { CHECK(self == &g_haste); return g_hasteSpeed; }
#pragma comment(linker, "/alternatename:?GetMeleeStrikeAnimationSpeedMultiplier@CTCHeroExperience@@QBEMXZ=@Strike@4")
extern "C" float __fastcall Strike(const void* self) { CHECK(self == &g_experience); return g_speed; }
#pragma comment(linker, "/alternatename:?GetMeleeStrikeAnimationSpeedMultiplierLimitLow@CTCHeroExperience@@QBEMXZ=@Low@4")
extern "C" float __fastcall Low(const void* self) { CHECK(self == &g_experience); return g_low; }
#pragma comment(linker, "/alternatename:?GetMeleeStrikeAnimationSpeedMultiplierLimitHigh@CTCHeroExperience@@QBEMXZ=@High@4")
extern "C" float __fastcall High(const void* self) { CHECK(self == &g_experience); return g_high; }
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@Slot@4")
extern "C" void* __fastcall Slot(const void* self) { CHECK(self == &g_carrying); return g_slot; }
#pragma comment(linker, "/alternatename:?GetAnimationSpeedValue@CTCWeapon@@QBEMXZ=@Value@4")
extern "C" float __fastcall Value(const void* self) { CHECK(self == &g_weaponTC); return g_value; }
#pragma comment(linker, "/alternatename:?PeekWorld@CThing@@IBEABVCWorld@@XZ=@World@4")
extern "C" const void* __fastcall World(const void* self) { CHECK(self == &g_self); return g_world; }
#pragma comment(linker, "/alternatename:?IsAffectedByBulletTime@CThing@@QBE_NXZ=@Affected@4")
extern "C" bool __fastcall Affected(const void* self) { CHECK(self == &g_self); return g_affected; }
#pragma comment(linker, "/alternatename:?GetBulletTimeSlowdownMultiplier@CBulletTimeManager@@QBEMXZ=@Slow@4")
extern "C" float __fastcall Slow(const void* self) { CHECK(self == g_bullet); return g_slow; }
enum { LOOK = 1, HASTE = 2, EXPERIENCE = 4, CARRYING = 8, WEAPON = 16, HOLES = 32 };
static void One(Thing& t, long id, void* tc, bool hole) { if (hole) Hole(t, id, &g_wrong, tc); else { Give(t, id - 1, &g_wrong); Give(t, id, tc); } }
static void Set(int parts)
{
    Init(g_self); Init(g_weapon); bool hole = (parts & HOLES) != 0; g_slot = &g_weapon; g_strike = g_hasted = g_stats = false; g_turning = g_affected = true;
    if (parts & LOOK) One(g_self, 0x43, &g_look, hole); if (parts & CARRYING) One(g_self, 0x46, &g_carrying, hole); if (parts & EXPERIENCE) One(g_self, 0x68, &g_experience, hole); if (parts & HASTE) One(g_self, 0x8C, &g_haste, hole);
    if (parts & WEAPON) One(g_weapon, 0x48, &g_weaponTC, hole);
    std::memset(g_action, 0, sizeof g_action); At<void*>(g_action, 0) = g_actionTable; At<void*>(&g_self, 0x100) = g_action; At<long>(g_action, 0x20) = 99; At<long>(g_action, 0x24) = 500;
    std::memset(g_bullet, 0, sizeof g_bullet); At<void*>(g_world, 0x68) = g_bullet;
    g_turn = 1.44f; g_hasteSpeed = 1.5f; g_speed = 1.25f; g_low = 0.75f; g_high = 3.0f; g_value = 1.0f; g_slow = 0.5f;
}
static bool Near(float a, double b) { double d = a - b; return d < 1e-5 && d > -1e-5; }
static double Want(int parts, bool haste, bool stats, bool bullet)
{
    double speed = 1, strike = 1, low = 0.5, high = 2;
    if (parts & LOOK && g_turning) speed *= g_turn;
    if (haste && parts & HASTE) speed *= (double)g_hasteSpeed * g_hasteSpeed;
    if (stats) {
        if (parts & EXPERIENCE) { strike = g_speed; low = g_low; high = g_high; }
        if (parts & CARRYING && g_slot && !(At<char>(&g_weapon, 0x91) & 1) && parts & WEAPON) strike *= g_value < 1 ? (1 - low) * (g_value + 1) + low : (high - 1) * g_value + 1;
        speed *= strike < low ? low : strike > high ? high : strike;
    }
    if (bullet) speed /= (double)g_slow * g_slow;
    return std::sqrt(speed);
}
int main()
{
    int p, how; g_actionTable[15] = (void*)IsStrike; g_actionTable[30] = (void*)ByHaste; g_actionTable[31] = (void*)ByStats;
    for (p = 0; p < 64; ++p) for (how = 0; how < 12; ++how) {
        bool haste = false, stats = false; if (p & HOLES && (p & 3) == 3 || p & HOLES && (p & 6) == 6 || p & HOLES && (p & 5) == 5 || p & HOLES && (p & 9) == 9 || p & HOLES && (p & 10) == 10 || p & HOLES && (p & 12) == 12) continue;     // a hole ends the map: one part each
        Set(p);
        if (how == 1) g_strike = haste = stats = true;
        if (how == 2) g_hasted = haste = true;
        if (how == 3) g_stats = stats = true;
        if (how == 4) { At<long>(g_action, 0x20) = 100; At<long>(g_action, 0x24) = 100; haste = stats = true; }
        if (how == 5) { At<long>(g_action, 0x20) = 100; At<long>(g_action, 0x24) = 99; }
        if (how == 6) { g_strike = g_hasted = g_stats = true; At<char>(g_action, 0x61) = 1; }          // a finished action
        if (how == 7) { At<void*>(&g_self, 0x100) = 0; }
        if (how == 8) { At<long>(g_action, 0x20) = 100; At<long>(g_action, 0x24) = 103; haste = stats = true; }
        if (how == 9) { g_strike = haste = stats = true; g_turning = false; g_slot = 0; }
        if (how == 10) { g_strike = haste = stats = true; At<char>(&g_weapon, 0x91) = 1; }
        if (how == 11) { At<long>(g_action, 0x20) = 104; }
        CHECK(Near(Row(&g_self), Want(p, haste, stats, false)));
    }
    Set(0); g_strike = true; std::memset(&g_self.Data[0x20], 0xFF, 0x14); At<long>(&g_self, 0x28) &= ~((1L << 3) | (1L << 6)); At<long>(&g_self, 0x2C) &= ~(1L << 8); At<long>(&g_self, 0x30) &= ~(1L << 12);
    CHECK(Near(Row(&g_self), Want(0, true, true, false)));                                        // every component but those that count
    Set(CARRYING | WEAPON); g_stats = true; g_value = 0.25f; At<unsigned char>(&g_weapon, 0x91) = 0xFE; CHECK(Near(Row(&g_self), Want(CARRYING | WEAPON, false, true, false)));
    static const float numbers[8] = { 0.0f, 0.25f, 0.5f, 0.9f, 1.0f, 1.2f, 2.0f, 5.0f }; int i, k;
    for (p = 0; p < 32; ++p) for (i = 0; i < 8; ++i) for (k = 0; k < 8; ++k) {
        Set(p); g_strike = true; g_speed = numbers[k]; g_value = numbers[i]; CHECK(Near(Row(&g_self), Want(p, true, true, false)));
        Set(p); g_stats = true; g_value = numbers[k]; g_low = 0.1f * i; g_high = 1.0f + i; CHECK(Near(Row(&g_self), Want(p, false, true, false)));
    }
    for (i = 0; i < 8; ++i) {                                          // bullet time: the flag or the count, and only for a thing that it touches
        Set(LOOK); g_affected = (i & 1) != 0; At<char>(g_bullet, 0xC) = (char)(i >> 1 & 1); At<long>(g_bullet, 4) = i >> 2 & 1; g_slow = 0.3f + i;
        CHECK(Near(Row(&g_self), Want(LOOK, false, false, g_affected && i > 1)));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006655a0_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
