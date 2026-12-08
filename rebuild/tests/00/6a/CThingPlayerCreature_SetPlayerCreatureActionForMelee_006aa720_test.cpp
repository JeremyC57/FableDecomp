// Behaviour test for CThingPlayerCreature::SetPlayerCreatureActionForMelee (0x006AA720), linked with the row's object: a zero-filled hero,
// target and weapon carry their components in the real CThing component map / bitset, every out-of-line callee is a recording stub,
// and the three action constructors are extern "C" stand-ins bound to the retail constructor names (the row only allocates, constructs
// and hands them to SetCurrentAction; the counted pointer then deletes them through vtable slot 0).
// Checked: flourish / block-counter ability choice (and none for other abilities or invalid ones), the carrying-box drop, the ranged
// weapon gate, stab v kick (stabbable / type 13 / stealth), the TARGETING_STAB flag and range test, the kickable IgnoreNavigationTest
// bypass v the navigation test (positions and the combat manager proximity passed through), the two auto-turn constructors (target
// attackable or not, weapon / direction / ability passed), no action when navigation fails, and balanced def reference counts.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_WEAPONTRAIL
#define FABLE_RETAIL_CTCCOMBAT_GETPMELEEFLOURISHABILITY
#define FABLE_RETAIL_CTCCOMBAT_GETPMELEEBLOCKCOUNTERABILITY
#define FABLE_RETAIL_CTCCOMBAT_ISMELEEBLOCKCOUNTERVALID
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_NCREATUREMODE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY
#define FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY_REF_INFERRED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCombat.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCStealth.h"
#include "engine/NCreatureMode.h"
#include "engine/CCombatManager.h"
#include "engine/CDefinitionManager.h"
class CCreatureAbilityDef; class CMeleeCombatAbilityDef; class CCreatureActionBase;

// ---- recorded world -------------------------------------------------------------------------------------------------------------
struct G {
    bool flourish_valid, counter_valid, stabbable, stealth_ok, in_range, navigable, attackable, melee_weapon, projectile_weapon;
    unsigned long mode_type; CThing* carried; int removed; bool removed_arg;
    unsigned long range_type; const C3DVector* nav_from; const C3DVector* nav_to; float nav_proximity; int nav_calls;
    int kind; const CThing* act_target; const CThing* act_weapon; const C3DVector* act_dir; const void* act_ability; int ctor_calls;
    const void* set_action; int set_calls; int deleted; long def_index; int subdef_lookups;
} g;

// A def pointee as the row sees it: vtable (slot 1 Delete, slot 14 GetPSubDefInfo const), IVRefCount at +4, PDefManager at +0x1C,
// CKickableDef::IgnoreNavigationTest at +0x50.
struct FakeDef {
    virtual void s0() {} virtual void Delete() const { ++g.deleted; } virtual void s2() {} virtual void s3() {} virtual void s4() {}
    virtual void s5() {} virtual void s6() {} virtual void s7() {} virtual void s8() {} virtual void s9() {} virtual void s10() {}
    virtual void s11() {} virtual void s12() {} virtual void s13() {}
    virtual const void* GetPSubDefInfo(const CCharString& name) const {
        const char* text; memcpy(&text, &name, sizeof text); ++g.subdef_lookups;
        return (HasKickable && strcmp(text, "CKickableDef") == 0) ? SubInfo : 0;
    }
    unsigned long RefCount; char pad1[0x1C - 8]; void* PDefManager; char pad2[0x50 - 0x20]; bool IgnoreNavigationTest; char pad3[0x40];
    bool HasKickable; long SubInfo[2];
};
static FakeDef thing_def, kick_def, flourish_def, counter_def;
static void SetDef(void* defptr, FakeDef* def) { memcpy(defptr, &def, sizeof def); ++def->RefCount; }

// ---- stubs for the row's out-of-line callees ------------------------------------------------------------------------------------
CCharString::CCharString(const char* text, long) { memcpy(this, &text, sizeof text); }
CCharString::~CCharString() {}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{ g.def_index = index; CDefPointer<CDefClassBase> r; SetDef(&r, &kick_def); return r; }
bool CTCCombat::IsMeleeFlourishValid() const { return g.flourish_valid; }
bool CTCCombat::IsMeleeBlockCounterValid() const { return g.counter_valid; }
CDefPointer<const CMeleeCombatAbilityDef> CTCCombat::GetPMeleeFlourishAbility() const
{ CDefPointer<const CMeleeCombatAbilityDef> r; SetDef(&r, &flourish_def); return r; }
CDefPointer<const CMeleeCombatAbilityDef> CTCCombat::GetPMeleeBlockCounterAbility() const
{ CDefPointer<const CMeleeCombatAbilityDef> r; SetDef(&r, &counter_def); return r; }
struct FakeMode { virtual ~FakeMode() {} virtual unsigned long GetType() const { return g.mode_type; } };
static FakeMode fake_mode;
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const
{ return *reinterpret_cast<CTCCreatureModeManager::CModeBase*>(&fake_mode); }
CThing* CTCCarrying::RemoveThingFromPrimarySlot(bool b) { ++g.removed; g.removed_arg = b; return 0; }
CThing* CTCCarrying::GetThingInPrimarySlot() const { return g.carried; }
bool CTCWeapon::IsMeleeWeapon() const { return g.melee_weapon; }
bool CTCWeapon::IsProjectileWeapon() const { return g.projectile_weapon; }
namespace NPlayerTargeting {
bool __fastcall IsThingInTargetingRangeForTargetType(const CThing&, const CThing&, unsigned long type) { g.range_type = type; return g.in_range; }
}
namespace NCreatureMode {
bool __fastcall IsStabbableByHero(const CThing&) { return g.stabbable; }
bool __fastcall IsAbleToBeAttacked(const CThing&) { return g.attackable; }
}
static char manager_buf[0x100];
CCombatManager& CThingCreatureBase::GetCombatManager() { return *reinterpret_cast<CCombatManager*>(manager_buf); }
static C3DVector hero_pos, target_pos;
static CThing* hero_thing; static CThing* target_thing;
const C3DVector& CThing::GetPos() const { return this == hero_thing ? hero_pos : target_pos; }
bool CTCCreatureNavigation::IsAbleToNavigateFromPosToPos(const C3DVector& from, const C3DVector& to, float proximity) const
{ g.nav_from = &from; g.nav_to = &to; g.nav_proximity = proximity; ++g.nav_calls; return g.navigable; }
bool CTCStealth::IsAvailableToPerformStealthAttack(const CThing&) const { return g.stealth_ok; }
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) { g.set_action = &action; ++g.set_calls; return true; }

// The three action constructors (no class body here: the row object holds the classes). Each is an extern "C" __fastcall stand-in mapped
// onto the retail constructor name by /alternatename (ecx = this, edx unused, the stack arguments popped by the callee: the __fastcall
// frame), as landed test 0x008C3CE0 does. The stand-in records its arguments and gives the block a test vptr whose slot 0 is a
// scalar deleting destructor, so the row's counted-pointer release (`push 1 ; call [vptr]`) is counted and frees the block.
struct TestActionVptr { virtual ~TestActionVptr() { ++g.deleted; } };
static TestActionVptr vptr_model;   // file scope: its own destructor runs only at exit
static void GiveVptr(void* self) { const TestActionVptr& model = vptr_model; void* vptr; memcpy(&vptr, &model, sizeof vptr); memcpy(self, &vptr, sizeof vptr); }
extern "C" void* __fastcall b12a_stab_ctor(void* self, int, CThingCreatureBase*, CThing* t)
{ GiveVptr(self); g.kind = 1; g.act_target = t; ++g.ctor_calls; return self; }
#pragma comment(linker, "/alternatename:??0CCombatAction_StabThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=@b12a_stab_ctor@16")
extern "C" void* __fastcall b12a_kick_ctor(void* self, int, CThingCreatureBase*, CThing* t)
{ GiveVptr(self); g.kind = 2; g.act_target = t; ++g.ctor_calls; return self; }
#pragma comment(linker, "/alternatename:??0CCombatAction_KickThingOnGround@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=@b12a_kick_ctor@16")
extern "C" void* __fastcall b12a_turn5_ctor(void* self, int, CThingCreatureBase*, CThing* t, const CThing* w, const C3DVector* d, const void* const* a)
{ GiveVptr(self); g.kind = 3; g.act_target = t; g.act_weapon = w; g.act_dir = d; g.act_ability = *a; ++g.ctor_calls; return self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_InterruptableMidAttackAutoTurn@@QAE@AAVCThingCreatureBase@@AAVCThing@@PBV2@ABVC3DVector@@ABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z=@b12a_turn5_ctor@28")
extern "C" void* __fastcall b12a_turn4_ctor(void* self, int, CThingCreatureBase*, const CThing* w, const C3DVector* d, const void* const* a)
{ GiveVptr(self); g.kind = 4; g.act_target = 0; g.act_weapon = w; g.act_dir = d; g.act_ability = *a; ++g.ctor_calls; return self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_InterruptableMidAttackAutoTurn@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@ABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z=@b12a_turn4_ctor@24")

// ---- fixture objects ------------------------------------------------------------------------------------------------------------
struct ThingAccess : CThingPlayerCreature {
    // The component bitset word and the sorted CVectorMap vector (start / finish / end-of-storage) written in place, as the row reads them.
    static std::pair<ETCInterfaceType, CTCBase*> Store[3][8]; static int Used[3];
    static void AddTC(CThing* t, int slot, ETCInterfaceType type, void* tc)
    {
        ThingAccess* a = static_cast<ThingAccess*>(static_cast<CThingPlayerCreature*>(t));
        unsigned long* words = reinterpret_cast<unsigned long*>(&a->UsingComponents);
        words[type / 32] |= 1UL << (type % 32);
        std::pair<ETCInterfaceType, CTCBase*>* arr = Store[slot]; int n = Used[slot];
        int i = n; while (i > 0 && arr[i - 1].first > type) { arr[i] = arr[i - 1]; --i; }
        arr[i].first = type; arr[i].second = static_cast<CTCBase*>(tc); Used[slot] = ++n;
        void* ptrs[3] = { arr, arr + n, arr + 8 };
        memcpy(&a->Components, ptrs, sizeof ptrs);
    }
    static void SetDead(CThing* t, bool dead) { static_cast<ThingAccess*>(static_cast<CThingPlayerCreature*>(t))->Dead = dead ? 1 : 0; }
    static void SetBaseDef(CThing* t, FakeDef* d) { SetDef(&static_cast<ThingAccess*>(static_cast<CThingPlayerCreature*>(t))->PBaseDef, d); }
    static void Melee(CThingPlayerCreature* p, const C3DVector& dir, CThing* target, const CCreatureAbilityDef& ability)
    { static_cast<ThingAccess*>(p)->SetPlayerCreatureActionForMelee((ECombatZone)2, dir, target, ability); }
};
static char hero_mem[sizeof(CThingPlayerCreature)], target_mem[sizeof(CThingPlayerCreature)], weapon_mem[sizeof(CThingPlayerCreature)];
static char combat[0x100], modes[0x100], carrying[0x100], navigation[0x100], stealth[0x100], targeted[0x100], weapon_tc[0x100];
static char ability_mem[0x44];
static CThingPlayerCreature* hero; static CThing* weapon;
static C3DVector direction;

static int failures;
static void Check(bool ok, const char* what) { if (!ok) { ++failures; printf("FAIL %s\n", what); } }
std::pair<ETCInterfaceType, CTCBase*> ThingAccess::Store[3][8]; int ThingAccess::Used[3];
struct Case { long ability; bool flourish, counter; unsigned long mode; bool weapon_alive, melee, projectile; bool target_alive;
              unsigned long flags; unsigned char type; bool stabbable, stealth_ok, in_range, has_kick, ignore_nav, navigable, attackable; };
static void Run(const Case& c, const char* name, int kind, const void* ability_def, bool nav_called)
{
    memset(&g, 0, sizeof g);
    g.flourish_valid = c.flourish; g.counter_valid = c.counter; g.mode_type = c.mode; g.carried = weapon; g.melee_weapon = c.melee;
    g.projectile_weapon = c.projectile; g.stabbable = c.stabbable; g.stealth_ok = c.stealth_ok; g.in_range = c.in_range;
    g.navigable = c.navigable; g.attackable = c.attackable;
    ThingAccess::SetDead(weapon, !c.weapon_alive); ThingAccess::SetDead(target_thing, !c.target_alive);
    memcpy(targeted + 0xC, &c.flags, sizeof c.flags);                     // CTCTargeted::TargetingFlags (+0x0C, header assert)
    target_thing->Type = c.type;
    thing_def.HasKickable = c.has_kick; kick_def.IgnoreNavigationTest = c.ignore_nav;
    memcpy(ability_mem + 0x3C, &c.ability, sizeof c.ability);           // CCreatureAbilityDef::Type (+0x3C)
    unsigned long refs[4] = { thing_def.RefCount, kick_def.RefCount, flourish_def.RefCount, counter_def.RefCount };
    ThingAccess::Melee(hero, direction, target_thing, *reinterpret_cast<const CCreatureAbilityDef*>(ability_mem));
    char what[128];
    sprintf(what, "%s: action kind %d (want %d)", name, g.kind, kind); Check(g.kind == kind, what);
    sprintf(what, "%s: SetCurrentAction / delete", name);
    Check(g.set_calls == (kind ? 1 : 0) && g.ctor_calls == (kind ? 1 : 0) && g.deleted == (kind ? 1 : 0), what);
    sprintf(what, "%s: ability passed", name); Check(kind < 3 || g.act_ability == ability_def, what);
    sprintf(what, "%s: auto-turn arguments", name);
    Check(kind < 3 || (g.act_weapon == weapon && g.act_dir == &direction && (kind == 4 || g.act_target == target_thing)), what);
    sprintf(what, "%s: stab / kick target", name); Check(kind == 0 || kind > 2 || g.act_target == target_thing, what);
    sprintf(what, "%s: navigation test", name);
    Check(nav_called ? (g.nav_calls == 1 && g.nav_from == &hero_pos && g.nav_to == &target_pos && g.nav_proximity == 2.5f) : g.nav_calls == 0, what);
    sprintf(what, "%s: box drop", name); Check(c.mode == 34 ? (g.removed == 1 && !g.removed_arg) : g.removed == 0, what);
    sprintf(what, "%s: def references balanced", name);
    Check(thing_def.RefCount == refs[0] && kick_def.RefCount == refs[1] && flourish_def.RefCount == refs[2] && counter_def.RefCount == refs[3], what);
}

int main()
{
    hero = reinterpret_cast<CThingPlayerCreature*>(hero_mem); hero_thing = hero;
    target_thing = reinterpret_cast<CThingPlayerCreature*>(target_mem); weapon = reinterpret_cast<CThingPlayerCreature*>(weapon_mem);
    ThingAccess::AddTC(hero, 0, CTCCombat::StatGetInterfaceType(), combat);
    ThingAccess::AddTC(hero, 0, CTCCreatureModeManager::StatGetInterfaceType(), modes);
    ThingAccess::AddTC(hero, 0, CTCCarrying::StatGetInterfaceType(), carrying);
    ThingAccess::AddTC(hero, 0, CTCCreatureNavigation::StatGetInterfaceType(), navigation);
    ThingAccess::AddTC(hero, 0, CTCStealth::StatGetInterfaceType(), stealth);
    ThingAccess::AddTC(target_thing, 1, CTCTargeted::StatGetInterfaceType(), targeted);
    ThingAccess::AddTC(weapon, 2, CTCWeapon::StatGetInterfaceType(), weapon_tc);
    ThingAccess::SetBaseDef(target_thing, &thing_def);
    thing_def.PDefManager = manager_buf; thing_def.SubInfo[0] = 77; kick_def.RefCount = 1; flourish_def.RefCount = 1; counter_def.RefCount = 1;
    float proximity = 2.5f; memcpy(manager_buf + 0x28, &proximity, sizeof proximity);   // CCombatManager::ProximityForNavigation (+0x28)
    //            abil fl  cnt  mode wal  mel  proj tal  flags type stab stl  rng  kick ign  nav  att
    Case melee  = { 0, true, true, 0, true, true, false, true, 4, 0, false, false, false, false, false, false, true };
    Run(melee, "attack ability, target attackable", 3, 0, false);
    Case fl = melee; fl.ability = 1; Run(fl, "flourish valid", 3, &flourish_def, false);
    Case fl2 = fl; fl2.flourish = false; Run(fl2, "flourish invalid", 3, 0, false);
    Case bc = melee; bc.ability = 7; Run(bc, "block counter valid", 3, &counter_def, false);
    Case bc2 = bc; bc2.counter = false; Run(bc2, "block counter invalid", 3, 0, false);
    Case un = melee; un.attackable = false; Run(un, "target not attackable", 4, 0, false);
    Case dead = melee; dead.target_alive = false; Run(dead, "target dead", 4, 0, false);
    Case box = melee; box.mode = 34; Run(box, "carrying a box", 3, 0, false);
    Case rng = melee; rng.melee = false; rng.projectile = true; Run(rng, "ranged weapon", 0, 0, false);
    Case rng2 = rng; rng2.weapon_alive = false; Run(rng2, "dead ranged weapon", 3, 0, false);
    Case kick = melee; kick.in_range = true; kick.navigable = true; Run(kick, "kick, navigable", 2, 0, true);
    if (g.range_type != 4) { ++failures; printf("FAIL range type %lu\n", g.range_type); }
    Case nonav = kick; nonav.navigable = false; Run(nonav, "kick, not navigable", 0, 0, true);
    Case ign = nonav; ign.has_kick = true; ign.ignore_nav = true; Run(ign, "kickable ignores navigation", 2, 0, false);
    if (g.def_index != 77) { ++failures; printf("FAIL kickable def index %ld\n", g.def_index); }
    Case kick2 = nonav; kick2.has_kick = true; Run(kick2, "kickable, navigation needed", 0, 0, true);
    Case stab = kick; stab.stabbable = true; stab.stealth_ok = true; Run(stab, "stab", 1, 0, true);
    Case stab13 = kick; stab13.type = 13; stab13.stealth_ok = true; Run(stab13, "stab type 13", 1, 0, true);
    Case nost = stab; nost.stealth_ok = false; Run(nost, "stabbable, no stealth attack", 2, 0, true);
    Case flag = kick; flag.flags = 8; Run(flag, "not stab-targetable", 3, 0, false);
    Case far = kick; far.in_range = false; Run(far, "out of range", 3, 0, false);
    Case farr = rng; farr.in_range = true; farr.navigable = true; Run(farr, "ranged weapon still kicks", 2, 0, true);
    if (failures == 0) printf("006aa720_TEST PASS\n");
    return failures ? 1 : 0;
}