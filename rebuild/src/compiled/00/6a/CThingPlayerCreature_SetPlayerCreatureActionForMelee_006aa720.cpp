// CThingPlayerCreature::SetPlayerCreatureActionForMelee(ECombatZone zone, const C3DVector& direction, CThing* target, const CCreatureAbilityDef& ability)
//   -- pick the hero's melee action: a flourish / block-counter ability when valid, drop a carried box, then stab or kick a
//   stab-targetable target in range (navigation permitting), else (not holding a projectile weapon) an auto-turning attack.
// Leaf: ?SetPlayerCreatureActionForMelee@CThingPlayerCreature@@IAEXW4ECombatZone@@ABVC3DVector@@PAVCThing@@ABVCCreatureAbilityDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AA720, 1212 bytes, `ret 10h`. Body = FableWin 0x01DEED50's statement order (hand732 draft, B12A).
// Inferred: FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY_REF_INFERRED (engine/CCombatManager.h) makes GetProximityForNavigation return
//   `const float&`. All three later VC10 PDBs give `float` by value (QBEMXZ); retail reads the value like a reference at this call site
//   (0x006AAA24: +0x28 read straight off the manager into the argument push) as at 0x0093D351; the by-value form gives the return-value
//   home. Owner decision 2026-11-22: land as Inferred, naming both call sites (pending/2026-11-22_auth18/0093d270/TERMINAL.md; landed
//   precedent 0x0093D270).
// GetSubDef<CKickableDef> is out of line in retail (0x006AE260, landed) with its body visible in this TU (shared
//   engine/CDefClassBase_GetSubDef.h, FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE as landed 0x0066BC10): the visible body lets c2
//   keep the kickable def in a register for its release (`dec dword ptr [ecx+4]`, 0x006AAAEE); declaration-only it is the count-ref shape.
// Names: ECreatureAbility / ETargetingType enumerators from FableWin.pdb LF_ENUM records (one PDB set); every callee is the bound
//   spelling (NPlayerTargeting::IsThingInTargetingRangeForTargetType 0x00802D10, NCreatureMode::IsStabbableByHero 0x0085F070 /
//   IsAbleToBeAttacked 0x0085FB30, the action constructors 0x0087FDF0 / 0x0087FD20 / 0x0087CDF0 / 0x0087CEC0 as Ego_r.pdb).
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
#define FABLE_RETAIL_CKICKABLEDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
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
#define FABLE_RETAIL_CCOMBATACTION_STABTHING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_STABTHING_CTOR
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_CTOR
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_CTORS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCombat.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCTargeted.h"
#include "engine/ETargetingType.h"
#include "engine/CKickableDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCStealth.h"
#include "engine/NCreatureMode.h"
#include "engine/NPlayerTargeting.h"
#include "engine/CCombatManager.h"
#include "engine/CParentDefClassBase.h"
// CCreatureAbilityDef: engine/_quarantine/ only (header-less for the local-model rule, EXTRA_RULES 2026-11-20); modelled here in the
// landed 0x0045933D sibling's shape. RTTI .?AVCCreatureAbilityDef@@ : CParentDefClassBase; Ego_r ECreatureAbility Type at +0x40,
// retail +0x3C (def_schema.json retail_off 60). Enumerators: FableWin.pdb LF_ENUM ECreatureAbility (one PDB set).
enum ECreatureAbility {
    CREATURE_ABILITY_TYPE_ATTACK = 0,
    CREATURE_ABILITY_TYPE_FLOURISH = 1,
    CREATURE_ABILITY_TYPE_FLOURISH_360_CW = 2,
    CREATURE_ABILITY_TYPE_FLOURISH_360_ACW = 3,
    CREATURE_ABILITY_TYPE_FLOURISH_UPTHRUST_LEFT = 4,
    CREATURE_ABILITY_TYPE_FLOURISH_UPTHRUST_RIGHT = 5,
    CREATURE_ABILITY_TYPE_FLOURISH_MAXIMUM_DAMAGE = 6,
    CREATURE_ABILITY_TYPE_BREAK_BLOCK = 7,
    MAX_NUMBER_OF_CREATURE_ABILITIES = 8
};
class CCreatureAbilityDef : public CParentDefClassBase {
public:
    ECreatureAbility Type;                                   // +0x3c
};
FABLE_STATIC_ASSERT(offsetof(CCreatureAbilityDef, Type) == 0x3c);
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatAction_StabThing.h"
#include "engine/CCombatAction_KickThingOnGround.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"

namespace NCreatureMode {
bool __fastcall IsStabbableByHero(const CThing& thing);                 // 0x0085F070 (Ego_r / FableWin ?IsStabbableByHero@NCreatureMode@@YI_NABVCThing@@@Z)
bool __fastcall IsAbleToBeAttacked(const CThing& thing);                // 0x0085FB30 (?IsAbleToBeAttacked@NCreatureMode@@YI_NABVCThing@@@Z)
}
namespace NPlayerTargeting {
bool __fastcall IsThingInTargetingRangeForTargetType(const CThing& thing, const CThing& target, unsigned long type);   // 0x00802D10
}


void CThingPlayerCreature::SetPlayerCreatureActionForMelee(ECombatZone zone, const C3DVector& direction, CThing* target,
                                                          const CCreatureAbilityDef& ability)
{
    CTCCombat* combat;
    GetTC(&combat);
    CDefPointer<const CMeleeCombatAbilityDef> melee_ability(NULL_DEF);
    if (ability.Type == CREATURE_ABILITY_TYPE_FLOURISH && combat->IsMeleeFlourishValid())
        melee_ability = combat->GetPMeleeFlourishAbility();
    else if (ability.Type == CREATURE_ABILITY_TYPE_BREAK_BLOCK && combat->IsMeleeBlockCounterValid())
        melee_ability = combat->GetPMeleeBlockCounterAbility();
    const CTCCreatureModeManager* modes;
    if (PeekTC(&modes) && modes->GetCurrentMode().GetType() == NCreatureMode::MODE_CARRYING_GENERIC_BOX) {
        CTCCarrying* carrying;
        GetTC(&carrying);
        carrying->RemoveThingFromPrimarySlot(false);
    }
    bool ranged = false;
    CThing* weapon = 0;
    const CTCCarrying* carrying;
    if (PeekTC(&carrying)) {
        weapon = carrying->GetThingInPrimarySlot();
        const CTCWeapon* weapon_tc;
        if (IS_THING_ALIVE(weapon) && weapon->PeekTC(&weapon_tc) && !weapon_tc->IsMeleeWeapon() && weapon_tc->IsProjectileWeapon())
            ranged = true;
    }
    CCountedPointer<CCreatureActionBase> action;
    const CTCTargeted* targeted;
    if (IS_THING_ALIVE(target) && target->GetTC(&targeted) && (targeted->GetTargetingFlags() & TARGETING_STAB)
        && NPlayerTargeting::IsThingInTargetingRangeForTargetType(*this, *target, TARGETING_STAB)) {
        {
            bool ignore_navigation = false;
            CDefPointer<const CKickableDef> kickable(NULL_DEF);
            if (target->GetPBaseDef()->GetSubDef(&kickable))
                ignore_navigation = kickable->IgnoreNavigationTest;
            const CTCCreatureNavigation* navigation;
            GetTC(&navigation);
            if (ignore_navigation
                || navigation->IsAbleToNavigateFromPosToPos(GetPos(), target->GetPos(), GetCombatManager().GetProximityForNavigation())) {
                CTCStealth* stealth;
                if ((NCreatureMode::IsStabbableByHero(*target) || target->GetType() == 13) && GetTC(&stealth)
                    && stealth->IsAvailableToPerformStealthAttack(*this))
                    action.reset(new CCombatAction_StabThing(*this, *target));
                else
                    action.reset(new CCombatAction_KickThingOnGround(*this, *target));
            }
        }
    } else if (!ranged) {
        if (IS_THING_ALIVE(target) && NCreatureMode::IsAbleToBeAttacked(*target))
            action.reset(new CCreatureAction_InterruptableMidAttackAutoTurn(*this, *target, weapon, direction, melee_ability));
        else
            action.reset(new CCreatureAction_InterruptableMidAttackAutoTurn(*this, weapon, direction, melee_ability));
    }
    if (action.Get())
        SetCurrentAction(*action);
}