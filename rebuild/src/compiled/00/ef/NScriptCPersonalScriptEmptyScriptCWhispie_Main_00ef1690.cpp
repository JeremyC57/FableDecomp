// NScript::CPersonalScript_EmptyScript::CWhispie::Main() -- button-tutorial test entity: sheathe Me's weapons, then loop: wait for each of the ranged-unsheathe / first-person-targeting / lock-target / fire-ranged buttons to be pressed and released and for projectile-weapon mode to switch on and off, posting a screen message at each edge
// Leaf: ?Main@CWhispie@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF1690, 1237 bytes (+ int3 padding), plain `ret`. Literals "You pressed the unsheathe ranged
//   weapon button!" 0x012F60C0, "You let go!" 0x012F60B4, "You pressed the first person targeting button!" 0x012F6084, "You pressed
//   the lock target button!" 0x012F6060, "You pressed the fire ranged weapon button!" 0x012F6034, "You're in projectile weapon mode!"
//   0x012F6010, "Now you're not!" 0x012F6000.
// Identity (two sources): vtable 0x012F5FE4 slot 1 (CEntityScriptBase layout: slot 0 ??_G, slot 1 Main, slot 2 Init); Ego_r.pdb
//   ?Main@CWhispie@CPersonalScript_EmptyScript@NScript@@EAEXXZ (CWhispie 28 bytes: ParentClass +0x14 CPersonalScript_EmptyScript*,
//   PMasterData +0x18 CEmptyData*); sibling of the landed CPersonalScript_EmptyScript::CLeader::Init 0x00EF3ED0.
// Callees: CIsThingAlive (vtable 0x012C32F0, out-of-line dtor 0x00E241B0), CScriptThing copy 0x004ABE90, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0; GameCalls slots 7 NewScriptFrame, 506
//   EntitySheatheWeapons, 65..69 IsPlayerHolding{UnsheatheRangedWeapon,LockTarget,FireRangedWeapon,FirstPersonTargeting}Button /
//   IsHeroInProjectileWeaponMode, 112 AddScreenMessage.
// TU: shared headers (engine/CPersonalScript_EmptyScript.h owner class, CEntityScriptBase, CIsThingAlive), as the landed same-script sibling CPersonalScript_EmptyScript::CTrappedMan::Main 0x00EF1E10
//   (retail calls 0x00E241B0, CIsThingAlive's destructor, for the predicate).
// Model: the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CPersonalScript_EmptyScript::CWhispie::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySheatheWeapons(Me, false);
    while (!IsActiveThreadTerminating()) {
        while (!Game->IsPlayerHoldingUnsheatheRangedWeaponButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You pressed the unsheathe ranged weapon button!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (Game->IsPlayerHoldingUnsheatheRangedWeaponButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You let go!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (!Game->IsPlayerHoldingFirstPersonTargetingButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You pressed the first person targeting button!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (Game->IsPlayerHoldingFirstPersonTargetingButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You let go!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (!Game->IsPlayerHoldingLockTargetButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You pressed the lock target button!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (Game->IsPlayerHoldingLockTargetButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You let go!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (!Game->IsPlayerHoldingFireRangedWeaponButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You pressed the fire ranged weapon button!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (Game->IsPlayerHoldingFireRangedWeaponButton()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You let go!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (!Game->IsHeroInProjectileWeaponMode()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("You're in projectile weapon mode!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        while (Game->IsHeroInProjectileWeaponMode()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        {
            CCharString message("Now you're not!");
            Game->AddScreenMessage(message, GROUP_SELECT_NONE);
        }
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CWhispie& other) { return new NScript::CPersonalScript_EmptyScript::CWhispie(other); }
}
