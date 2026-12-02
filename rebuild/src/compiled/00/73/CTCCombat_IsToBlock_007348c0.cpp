// Leaf: ?IsToBlock@CTCCombat@@ABE_NABVCHitParameters@@@Z
// Flags:
// Inline-budget: retail calls the shared STLport __find out of line at 00737880. The exact 249-byte pick-any body uses the existing noinline header control.
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_CHITPARAMETERS_BLOCKABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITY_MEMBERS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_MATH_TRIG_TWO_PI

#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CHitParameters.h"
#include "engine/CTCCombat.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CCombatAbilityBlockingData.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/GFCos.h"
#include "engine/NCreatureMode.h"
#include "stlport/fable_algorithm.h"
#include "fable_assert.h"

bool CTCCombat::IsToBlock(const CHitParameters& hit_params) const
{
    CThing* pthing_hitting = hit_params.GetPThingHitting();
    if (IS_THING_ALIVE(pthing_hitting)) {
        CIntelligentPointer<const CThing> ip_thing(pthing_hitting);
        if (std::find(AlwaysBlockThings.begin(), AlwaysBlockThings.end(), ip_thing) != AlwaysBlockThings.end()) {
            if (!CTCCarrying::IsThingCarryingWeapon(GetParentCreature())) {
                CThingCreatureBase& creature = const_cast<CThingCreatureBase&>(GetParentCreature());
                creature.UnsheathePrimaryWeapon();
            }
            return true;
        }
    }
    if (!hit_params.IsBlockable())
        return false;
    if (!NCreatureMode::IsAbleToBlock(GetParentThing()))
        return false;

    CThing* pattacker = hit_params.GetPThingHitting();
    CThing* pweapon = hit_params.GetPWeapon();
    EWeaponClass wclass = WC_UNARMED;
    const CTCWeapon* ptc_weapon;
    if (IS_THING_ALIVE(pweapon) && pweapon->PeekTC(&ptc_weapon))
        wclass = ptc_weapon->GetWeaponClass();

    TCombatAbilityList::const_iterator it;
    if (GetBlockAbilityIterator(it,wclass)) {
        const CCombatAbilityBlockingData* pblock_base_def = GFDebugPDynamicCast(it->second.first.Get(), (const CCombatAbilityBlockingData*)0);
        const CCombatAbility& combat_ability = it->second.second;
        const CTCCarrying* ptc_carrying;
        EWeaponClass defender_weapon_class = WC_UNARMED;
        if (GetParentThing().PeekTC(&ptc_carrying)) {
            CThing* pdefender_weapon = ptc_carrying->GetThingInPrimarySlot();
            if (pdefender_weapon != 0) {
                const CTCWeapon* ptc_defender_weapon;
                if (IS_THING_ALIVE(pdefender_weapon) && pdefender_weapon->PeekTC(&ptc_defender_weapon))
                    defender_weapon_class = ptc_defender_weapon->GetWeaponClass();
            }
        }
        if (!pblock_base_def->CanBlockWithWeaponClass(defender_weapon_class))
            return false;
        if (!IsBlocking() && !combat_ability.IsValid(*pblock_base_def,PeekWorld().GetWorldSeed()))
            return false;

        const CThing& thing = GetParentThing();
        C3DVector parent_facing = thing.GetPhysicsTC()->GetFacingVector();
        parent_facing.Z = 0.0f;
        parent_facing.AccurateNormalise();
        C3DVector to_enemy_pos = parent_facing;
        if (IS_THING_ALIVE(pattacker))
            to_enemy_pos = pattacker->GetPos() - thing.GetPos();
        to_enemy_pos.Z = 0.0f;
        to_enemy_pos.AccurateNormalise();
        const float block_angle = pblock_base_def->BlockAngle / 360.0f;
        if (to_enemy_pos.Dot(parent_facing) > GFCos(block_angle / 2.0f)) {
            bool block = false;
            const CTCPerceiveThing* tc_perceive_thing;
            if (!(GetParentThing().PeekTC(&tc_perceive_thing) && tc_perceive_thing->GetPerceivedThing() == pattacker
                  && !tc_perceive_thing->IsThingLineOfSight())) {
                FABLE_RETAIL_ASSERT(IS_THING_ALIVE(ParentCreature));
                if (IsBlocking()) {
                    block = true;
                } else {
                    const CTCHeroExperience* ptc_hero_exp;
                    if (GetParentThing().PeekTC(&ptc_hero_exp) && ptc_hero_exp->IsToAutoBlock() && !ParentCreature->IsPerformingAnyAction())
                        block = true;
                    else if (GetParentThing().GetType() != 2 && combat_ability.IsUsable())
                        block = true;
                }
            }
            return block;
        }
    }
    return false;
}
